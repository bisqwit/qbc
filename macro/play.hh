#include "macro/mixer.hh"
#include "macro/squarewave.hh"
#include "macro/event.hh"
#include "macro/varptr_readnum.hh"
#include "macro/varptr_readstr.hh"

#include <chrono>
#include <thread>
#include <list>
#include <cmath>

    void* PlayHandler = 0;
    int   PlayThreshold = 0;
    enum { TrappingActive=1, TrappingForgotten=-1, TrappingQueued=0 } PlayMode;
    int   PlayEventTriggered = 0; // 1-n = lowest-number "remaining notes" trigger that has not been handled yet

    void CheckPlayEventTrigger()
    {
        if(PlayMode == TrappingActive && PlayEventTriggered && PlayEventTriggered <= PlayThreshold)
        {
            PlayEventTriggered = 0;
            B_SetEvent(PlayHandler);
        }
    }

    bool Background = false;

    class Player: private SquareWavePlayer
    {
    private:
        struct Noterec
        {
            int    note;
            int    volume;
            double duration;
        };
        std::list<Noterec> Buffer;
        bool Triggerer = false;
        long double tick_error = 0;
    public:
        Player() : SquareWavePlayer(PITrate)
        {
        }

        // Duration = length of note in seconds
        void QueueNote(int notenum, int volume, double duration)
        {
            Noterec tmp;
            tmp.note     = notenum;
            tmp.volume   = volume;
            tmp.duration = duration;
            Buffer.push_back(tmp);
        }
        void Flush(std::vector<short>& audio, std::vector<NoisePlayer::Pitch>* pitch=nullptr, bool tandy=false)
        {
            while(!Buffer.empty())
            {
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
        void OnPlayKey()
        {
            // Marks this as a PLAY channel that controls when ON PLAY(n) events are triggered.
            Triggerer = true;
        }
    };

    class PlayParser: public Player
    {
        std::string ParseBuffer;
        size_t      ParsePosition;
        int         Octave;
        int         Tempo;
        int         Length;
        int         Volume;
        int         Rhythm; // n/8
        int         Notenum, Notelength;
    public:
        PlayParser() : ParseBuffer(), ParsePosition(0),
                       Octave(2), Tempo(120), Length(4), Volume(50),
                       Rhythm(7),
                       Notenum(), Notelength()
        {
        }
        void Feed(const std::string& pattern)
        {
            // Keep musical settings across statements, not consumed source.
            ParseBuffer = pattern;
            ParsePosition = 0;
            Parse();
        }
        void Parse()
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
                        Notelength = Length;
                        goto GotNote;
                    case 'P': case 'p':
                        ++ParsePosition;
                        Notenum = 0;
                        goto GetOptionalLength;
                    case 'C': case 'c': ++ParsePosition; Notenum = 1 + 0 + Octave*12; goto GetSharpFlat;
                    case 'D': case 'd': ++ParsePosition; Notenum = 1 + 2 + Octave*12; goto GetSharpFlat;
                    case 'E': case 'e': ++ParsePosition; Notenum = 1 + 4 + Octave*12; goto GetSharpFlat;
                    case 'F': case 'f': ++ParsePosition; Notenum = 1 + 5 + Octave*12; goto GetSharpFlat;
                    case 'G': case 'g': ++ParsePosition; Notenum = 1 + 7 + Octave*12; goto GetSharpFlat;
                    case 'A': case 'a': ++ParsePosition; Notenum = 1 + 9 + Octave*12; goto GetSharpFlat;
                    case 'B': case 'b': ++ParsePosition; Notenum = 1 + 11+ Octave*12; goto GetSharpFlat;
                    GetSharpFlat:
                        ParseBlank();
                        while(ParsePosition < ParseBuffer.size())
                            /**/ if(ParseBuffer[ParsePosition] == '+') { ++ParsePosition; ++Notenum; }
                            else if(ParseBuffer[ParsePosition] == '#') { ++ParsePosition; ++Notenum; }
                            else if(ParseBuffer[ParsePosition] == '-') { ++ParsePosition; --Notenum; if(Notenum < 1) B_ERROR(5); }
                            else break;
                    GetOptionalLength:
                        Notelength = (int)ParseNumber(Length);
                    GotNote:
                    {
                        if(Notenum > 84 || Notenum < 0 || Notelength<1 || Notelength>64) B_ERROR(5);
                        // tempo  = number of quarter notes in minute
                        // length = 4:quarternote, 8=half of quarternote
                        //
                        //    60 seconds = [tempo] quarternotes
                        //    60 seconds = [tempo] * [length] / 4   notes
                        //    second     = [tempo] * [length] / 240 notes
                        //    note = 240 / ([tempo] * [length]) seconds
                        double duration = (240.0 / 8) / (Tempo * Notelength);
                        double extras = 0, extrashift = 1;
                        ParseBlank();
                        while(ParsePosition < ParseBuffer.size() && ParseBuffer[ParsePosition] == '.')
                        {
                            ++ParsePosition;
                            extras += duration / (extrashift += extrashift);
                            ParseBlank();
                        }
                        // Dots extend the entire event, including its release.
                        duration += extras;
                        if(Rhythm == 8 || Notenum == 0 || Volume == 0)
                            QueueNote(Notenum, Volume, duration * 8);
                        else
                        {
                            QueueNote(Notenum, Volume, duration * Rhythm);
                            QueueNote(0,       Volume, duration * (8-Rhythm) );
                        }
                        break;
                    }
                    case 'X': case 'x':
                    {
                        ++ParsePosition;
                        std::string substring = VARPTR_ReadStr(ParseBuffer,ParsePosition);
                        ParseBuffer   = substring + ParseBuffer.substr(ParsePosition);
                        ParsePosition = 0;
                        break;
                    }
                }
            }
        }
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

    void IteratePlay(unsigned voices)
    {
        // Render into one block before making it visible to the callback.
        // Every voice starts at frame zero. Shorter voices leave silence.
        std::vector<short> mix, voice;
        std::vector<NoisePlayer::Pitch> pitch;
        for(auto& player : play_parsers)
        {
            voice.clear();
            player.Flush(voice, &player==&play_parsers[2] ? &pitch : nullptr, voices>1);
            if(mix.size()<voice.size()) mix.resize(voice.size());
            for(std::size_t i=0; i<voice.size(); ++i)
                mix[i] = short(std::clamp(int(mix[i])+voice[i],-32768,32767));
        }
        if(!mix.empty())
        {
            // NOISE is a parallel stream, not a prefix to the first PLAY.
            static const auto channel = mixer.GetIndependentMonoChannel();
            mixer.AddSamples(channel,mix.data(),mix.size(),pitch);
        }

        if(Background)
        {
            // TODO: Add notification when mixer has processed enough samples
            while(mixer.GetMaxQueueSeconds() >= 0.5)
            {
                B_ServiceUI();
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
            // FIXME: Conflicts with adlib
        }
        else
            WaitSound();
    }

