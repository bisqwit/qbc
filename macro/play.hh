#include "macro/mixer.hh"
#include "macro/squarewave.hh"
#include "macro/event.hh"
#include "macro/varptr_readnum.hh"
#include "macro/varptr_readstr.hh"

#include <cstdint>
#include <deque>
#include <vector>
#include <utility>
#include <string_view>
#include <cmath>

    static void (*B_NoteStarted)(unsigned) = nullptr;
    bool Background = false;

    class Player: private SquareWavePlayer
    {
    private:
        struct Noterec
        {
            int    note;
            int    volume;
            double duration;
            bool gap;
        };
        std::deque<Noterec> Buffer;
        long double tick_error = 0;
    public:
        Player() : SquareWavePlayer(PITrate)
        {
        }

        // Duration = length of note in seconds
        void QueueNote(int notenum, int volume, double duration, bool gap=false)
        {
            Noterec tmp;
            tmp.note     = notenum;
            tmp.volume   = volume;
            tmp.duration = duration;
            tmp.gap = gap;
            Buffer.push_back(tmp);
        }
        bool HasMore() const { return !Buffer.empty(); }

        // QBASIC QLENTH = 32 * 6 bytes. Articulation gaps consume a
        // record, but unlike an explicit P or N0 do not count in PLAY().
        static constexpr unsigned Capacity = 32;
        struct Start { std::uint64_t frame; bool gap; };
        using Starts = std::deque<Start>;
        void Flush(std::vector<short>& audio, std::vector<NoisePlayer::Pitch>* pitch=nullptr,
                   bool tandy=false, Starts* starts=nullptr, std::uint64_t base=0)
        {
            while(!Buffer.empty())
            {
                if(starts)
                {
                    // Bound the temporary PCM block as well as the queue.
                    // A long note still occupies only one slot.
                    if(starts->size() >= Capacity || audio.size() >= 2*mixer.GetRate()) break;
                    starts->push_back({base + audio.size(),Buffer.front().gap});
                }
                Noterec note = Buffer.front();
                Buffer.pop_front();
                // Round the accumulated clock, not each articulation fragment.
                long double ticks = tick_error + (long double)note.duration * PITrate;
                auto clocks = std::llround(ticks);
                tick_error = ticks - clocks;
                // N0 is a rest. C in octave zero is N1, hence O2 A = N34.
                unsigned hz = note.note ? unsigned(std::lround(440.0 * std::exp2((note.note-34)/12.0))) : 0;
                if(pitch && hz) pitch->push_back({audio.size(),hz});
                if(!hz || !note.volume)
                    SquareWavePlayer::Generate(0,clocks,&audio);
                else if(tandy)
                {
                    // Tandy V15 is full volume and each step down is 2 dB.
                    // Blip uses bipolar waves, so match the peak-to-peak
                    // swing of the unipolar SN76496 channel (32767/3).
                    int attenuation = 15 - std::min(note.volume,15);
                    double gain = std::pow(10.0,-attenuation/10.0);
                    SquareWavePlayer::SetVolume((100.0/12)*gain);
                    auto divider = SN76496::ToneDivider(hz);
                    auto period = std::lround(32.0 * divider * PITrate / SN76496::Clock);
                    SquareWavePlayer::GeneratePeriod(period,clocks,&audio);
                }
                else
                {
                    SquareWavePlayer::SetVolume(note.volume);
                    SquareWavePlayer::Generate(hz,clocks,&audio);
                }
            }
        }
        void Discard() { Buffer.clear(); }
        void ResetPlayer()
        {
            Discard();
            tick_error = 0;
            ResetWave();
        }
    };

    class PlayParser: public Player
    {
        std::string_view ParseBuffer;
        size_t      ParsePosition;
        int         Octave;
        int         Tempo;
        int         Length;
        int         Volume;
        int         Rhythm; // n/8
        int         Notenum, Notelength;
    public:
        enum class Timing { Nominal, PC, Tandy };
        Timing timing = Timing::Nominal;

        // Timing is independent of pitch generation. The PC speaker driver
        // clocks each 2.5 ms unit in 1.5 IRQs, dropping fractional IRQs.
        // Tandy is inferred from PLAYGRID and the capture, not LLSND.ASM.
        void QueueUnits(int note, unsigned units, bool gap=false)
        {
            if(timing == Timing::PC)
            {
                unsigned irqs = units + units/2;
                if(irqs) QueueNote(note,Volume,irqs * 2048.0 / PITrate,gap);
            }
            else
            {
                unsigned steps = units/2;
                if(steps) QueueNote(note,Volume,steps * 65536.0 / (11 * PITrate),gap);
            }
        }

        PlayParser() : ParseBuffer(), ParsePosition(0),
                       Octave(4), Tempo(120), Length(4), Volume(50),
                       Rhythm(7),
                       Notenum(), Notelength()
        {
        }
        void ResetMusic()
        {
            // GW-BASIC CLEAR/RUN restores the music defaults, including octave 4.
            ParseBuffer = {};
            ParsePosition = 0;
            Octave = 4;
            Tempo = 120;
            Length = 4;
            Volume = 50;
            Rhythm = 7;
            ResetPlayer();
        }
        void Feed(std::string_view pattern)
        {
            // All sources, including X arguments, are borrowed only during Feed.
            // Drop the view on errors too, before BASIC can resize a string.
            struct ResetView
            {
                std::string_view& text;
                ~ResetView() { text = {}; }
            } reset{ParseBuffer};
            ParseBuffer = pattern;
            ParsePosition = 0;
            Parse();
        }
        void Parse()
        B_TRACE_BEGIN
        {
/*
  Commands:
    "O" <number>     Sets current octave (0-6)
    "L" <number>     Sets length, L1=whole,  L2=half, ...L64
    "T" <number>     Sets number of quarter notes per minute (32-255, 120 default)
    "V" <number>     Sets volume (0-15)
    "<"              Decrease octave by one
    ">"              Increase octave by one
    <note>
     [#+-]           Explicitly increase or decrease note by one
     [<number>]      Explicit length for that note
     [.]*            Explicitly add half of length (c = 1/1, c.. = 1/1 + 1/2 + 1/4)
    "MB"             Play on background
    "MF"             Play on foreground
    "MS"             Staccato (6/8 note + 2/8 pause)
    "MN"             Normal   (7/8 note + 1/8 pause)
    "ML"             Legato   (8/8 note + 0/8 pause)
    "X" <offset>     Include substring from that address (offset is that returned by VARPTR$(stringvariable))
                      Use VARPTR_ReadStr()
  Numbers:
    [0-9]+           Integer
    "=" <offset>     Include numeric value from that address (offset is that returned by VARPTR$(numvariable))
                      Use VARPTR_ReadNum()
  Notes:
    "N" <number>     Note n (0-84, 0 = rest)
    [ABCDEFG]        Note 0..6 + octave*12
    P                Note 0
*/
            // X is a subroutine call: the caller resumes after the substring ends.
            std::vector<std::string_view> xstack;
            for(;;)
            {
                if(ParsePosition >= ParseBuffer.size())
                {
                    if(xstack.empty()) break;
                    ParseBuffer = xstack.back();
                    ParsePosition = 0;
                    xstack.pop_back();
                    continue;
                }
                switch(ParseBuffer[ParsePosition])
                {
                    case ' ':
                    case '\t':
                    case '\r':
                    case '\n':
                    case '\v':
                        ++ParsePosition;
                        break;
                    default: B_ERROR(5);
                    case 'O': case 'o':
                        ++ParsePosition;
                        Octave = ParseSetting(0,6);
                        break;
                    case 'L': case 'l':
                        ++ParsePosition;
                        Length = ParseSetting(1,64);
                        break;
                    case 'T': case 't':
                        ++ParsePosition;
                        Tempo = ParseSetting(32,255);
                        break;
                    case 'V': case 'v':
                        ++ParsePosition;
                        Volume = ParseSetting(0,100);
                        break;
                    case '<':
                        if(Octave > 0) --Octave;
                        ++ParsePosition;
                        break;
                    case '>':
                        if(Octave < 6) ++Octave;
                        ++ParsePosition;
                        break;
                    case 'M': case 'm':
                        ++ParsePosition;
                        if(ParsePosition >= ParseBuffer.size()) B_ERROR(5);
                        switch(ParseBuffer[ParsePosition++])
                        {
                            case 'B': case 'b': Background = true; break;
                            case 'F': case 'f': Background = false; break;
                            case 'S': case 's': Rhythm = 6; break;
                            case 'N': case 'n': Rhythm = 7; break;
                            case 'L': case 'l': Rhythm = 8; break;
                            default: B_ERROR(5);
                        }
                        break;
                    case 'N': case 'n':
                        ++ParsePosition;
                        Notenum = (int) ParseNumber();
                        goto GetOptionalLength;
                    case 'P': case 'p':
                    {
                        ++ParsePosition;
                        Notenum = 0;
                        // GW-BASIC requires a pause length. P0 is ignored.
                        ParseBlank();
                        bool has_pause = ParsePosition < ParseBuffer.size()
                            && ((ParseBuffer[ParsePosition] >= '0' && ParseBuffer[ParsePosition] <= '9')
                                || ParseBuffer[ParsePosition] == '=');
                        if(!has_pause) B_ERROR(5);
                        Notelength = (int) ParseNumber();
                        if(Notelength == 0) break;
                        goto GotNote;
                    }
                    case 'C': case 'c': ++ParsePosition; Notenum = 1 + 0 + Octave*12; goto GetSharpFlat;
                    case 'D': case 'd': ++ParsePosition; Notenum = 1 + 2 + Octave*12; goto GetSharpFlat;
                    case 'E': case 'e': ++ParsePosition; Notenum = 1 + 4 + Octave*12; goto GetSharpFlat;
                    case 'F': case 'f': ++ParsePosition; Notenum = 1 + 5 + Octave*12; goto GetSharpFlat;
                    case 'G': case 'g': ++ParsePosition; Notenum = 1 + 7 + Octave*12; goto GetSharpFlat;
                    case 'A': case 'a': ++ParsePosition; Notenum = 1 + 9 + Octave*12; goto GetSharpFlat;
                    case 'B': case 'b': ++ParsePosition; Notenum = 1 + 11+ Octave*12; goto GetSharpFlat;
                    GetSharpFlat:
                    {
                        ParseBlank();
                        int accidental = 0;
                        if(ParsePosition < ParseBuffer.size())
                        {
                            char a = ParseBuffer[ParsePosition];
                            if(a == '+' || a == '#') { accidental = 1; ++ParsePosition; }
                            else if(a == '-') { accidental = -1; ++ParsePosition; }
                        }
                        // GW-BASIC rejects accidentals that do not name a black key:
                        // B# / B+, C-, E# / E+, and F-.
                        int degree = (Notenum - 1) % 12;
                        if(accidental > 0 && (degree == 11 || degree == 4)) B_ERROR(5);
                        if(accidental < 0 && (degree == 0 || degree == 5)) B_ERROR(5);
                        Notenum += accidental;
                        if(Notenum < 1) B_ERROR(5);
                    }
                    GetOptionalLength:
                        Notelength = (int)ParseNumber(Length);
                        // A length of 0 means "use the current L setting".
                        if(Notelength == 0) Notelength = Length;
                    GotNote:
                    {
                        if(Notenum > 84 || Notenum < 0 || Notelength<1 || Notelength>64) B_ERROR(5);
                        // GWPLAYS.ASM computes whole 1/400 second units before
                        // dots, then divides the attack and gap independently.
                        // Preserve the fractional calculation in nominal mode.
                        unsigned dots = 0;
                        ParseBlank();
                        while(ParsePosition < ParseBuffer.size() && ParseBuffer[ParsePosition] == '.')
                        {
                            ++ParsePosition;
                            ++dots;
                            ParseBlank();
                        }
                        if(timing != Timing::Nominal)
                        {
                            unsigned units = 96000 / (Tempo * Notelength);
                            unsigned increment = units;
                            for(unsigned i=0; i<dots && increment; ++i)
                            {
                                increment /= 2;
                                units += increment;
                            }
                            if(Rhythm == 8 || Notenum == 0)
                                QueueUnits(Notenum,units);
                            else
                            {
                                QueueUnits(Notenum,units*Rhythm/8);
                                QueueUnits(0,units*(8-Rhythm)/8,true);
                            }
                            break;
                        }
                        double duration = (240.0 / 8) / (Tempo * Notelength);
                        double increment = duration;
                        for(unsigned i=0; i<dots && increment; ++i)
                        {
                            increment *= 0.5;
                            duration += increment;
                        }
                        if(Rhythm == 8 || Notenum == 0 || Volume == 0)
                            QueueNote(Notenum, Volume, duration * 8);
                        else
                        {
                            QueueNote(Notenum, Volume, duration * Rhythm);
                            QueueNote(0,       Volume, duration * (8-Rhythm),true);
                        }
                        break;
                    }
                    case 'X': case 'x':
                    {
                        ++ParsePosition;
                        std::string_view substring = VARPTR_ReadStr(ParseBuffer,ParsePosition);
                        if(xstack.size() >= 32) B_ERROR(7); // out of memory, as GW-BASIC does when the X stack fills
                        xstack.push_back(ParseBuffer.substr(ParsePosition));
                        ParseBuffer = substring;
                        ParsePosition = 0;
                        break;
                    }
                }
            }
        }
        B_TRACE_END(ParseBuffer,ParsePosition)
    private:
        // Validate before changing persistent state. RESUME NEXT must never
        // leave subsequent statements with a zero tempo or note length.
        int ParseSetting(int minvalue, int maxvalue)
        {
            int value = ParseNumber();
            if(value<minvalue || value>maxvalue) B_ERROR(5);
            return value;
        }

        int ParseNumber(int defaultvalue = -1)
        {
            ParseBlank();
            if(ParsePosition<ParseBuffer.size() && ParseBuffer[ParsePosition]=='=')
            {
                ++ParsePosition;
                auto value = VARPTR_ReadNum(ParseBuffer,ParsePosition);
                if(!(value>=0 && value<=255)) B_ERROR(5);
                return int(value);
            }
            auto start = ParsePosition;
            int result = 0;
            while(ParsePosition<ParseBuffer.size() && ParseBuffer[ParsePosition]>='0'
                  && ParseBuffer[ParsePosition]<='9')
            {
                result = result*10 + ParseBuffer[ParsePosition++] - '0';
                if(result>255) B_ERROR(5);
            }
            if(ParsePosition!=start) return result;
            if(defaultvalue<0) B_ERROR(5);
            return defaultvalue;
        }

        void ParseBlank()
        {
            while(ParsePosition < ParseBuffer.size())
            {
                switch(ParseBuffer[ParsePosition])
                {
                    case ' ':
                    case '\t':
                    case '\r':
                    case '\n':
                    case '\v':
                        ++ParsePosition;
                        break;
                    default:
                        return;
                }
            }
        }
    };

    PlayParser play_parsers[3];

    // The producer owns the cursors. SDL only consumes mixed PCM. A slot
    // becomes free when playback starts that record, not when it finishes.
    struct PlayQueue
    {
        std::size_t channel = std::size_t(-1);
        std::uint64_t submitted = 0;
        Player::Starts starts[3];

        unsigned Notes() const
        {
            // The first voice controls ON PLAY. The numeric argument of
            // PLAY(n) is a dummy, not a channel selector.
            return std::count_if(starts[0].begin(),starts[0].end(),
                                 [](auto record) { return !record.gap; });
        }
        void Reclaim()
        {
            if(channel == std::size_t(-1)) return;
            auto played = submitted - mixer.QueuedFrames(channel);
            for(auto& q : starts)
                while(!q.empty() && q.front().frame < played)
                {
                    bool notify = Background && &q==starts && !q.front().gap && B_NoteStarted;
                    q.pop_front();
                    if(notify) B_NoteStarted(Notes());
                }
        }
        void Clear()
        {
            if(channel != std::size_t(-1)) mixer.ClearPlayChannel(channel);
            submitted = 0;
            for(auto& q : starts) q.clear();
        }
    };
    static PlayQueue play_queue;

    [[maybe_unused]] void ResetPlayState()
    {
        play_queue.Clear();
        for(auto& player : play_parsers) player.ResetMusic();
        Background = false;
    }

    [[maybe_unused]] void IteratePlay(unsigned voices)
    {
        std::vector<short> audio[3], mix;
        std::vector<NoisePlayer::Pitch> pitch;
        auto& queue = play_queue;
        for(;;)
        {
            queue.Reclaim();
            // Publish only the common prefix of unfinished voices. A voice
            // that has finished the statement contributes silence thereafter.
            std::size_t ready = std::size_t(-1);
            std::size_t longest = 0;
            for(unsigned i=0; i<3; ++i)
            {
                auto& player = play_parsers[i];
                auto& voice = audio[i];
                player.Flush(voice, i==2 ? &pitch : nullptr, voices>1,
                             &queue.starts[i], queue.submitted);
                if(player.HasMore()) ready = std::min(ready,voice.size());
                longest = std::max(longest,voice.size());
            }
            if(!ready)
            {
                B_ServiceUI();
                SDL_Delay(1);
                continue;
            }
            mix.assign(std::min(longest,ready),0);
            if(!mix.empty())
            {
                for(auto& voice : audio)
                {
                    auto n = std::min(voice.size(),mix.size());
                    for(std::size_t i=0; i<n; ++i)
                        mix[i] = short(std::clamp(int(mix[i])+voice[i],-32768,32767));
                    voice.erase(voice.begin(),voice.begin()+n);
                }
                // Third-voice pitch events must stay aligned across refills.
                auto end = std::find_if(pitch.begin(),pitch.end(),
                                        [&](auto p) { return p.frame >= mix.size(); });
                if(queue.channel == std::size_t(-1))
                    queue.channel = mixer.GetIndependentMonoChannel();
                mixer.AddSamples(queue.channel,mix.data(),mix.size(),{pitch.begin(),end});
                queue.submitted += mix.size();
                pitch.erase(pitch.begin(),end);
                for(auto& p : pitch) p.frame -= mix.size();
            }
            if(ready == std::size_t(-1)) break;
        }
        if(!Background)
        {
            WaitSound();
            queue.Reclaim(); // Never report foreground entries after switching back to MB.
        }
    }
