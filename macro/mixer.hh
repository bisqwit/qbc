#include <SDL.h>
#include <algorithm>
#include <vector>
#include <cstring>
#include "macro/ui_service.hh"
#include "macro/sn76496.hh"

    static constexpr unsigned long PITrate = 0x1234DD;

    class Mixer
    {
        SDL_AudioDeviceID device=0;
        struct Guard
        {
            SDL_AudioDeviceID id;
            explicit Guard(SDL_AudioDeviceID d): id(d) { SDL_LockAudioDevice(id); }
            ~Guard() { SDL_UnlockAudioDevice(id); }
        };
        struct Channel
        {
            bool stereo;
            std::vector<short> samples;
            std::size_t offset=0;
            std::size_t pending() const { return samples.size()-offset; }
        };
        std::vector<Channel> channels;
        NoisePlayer noise{GetRate()};
        std::uint64_t noiseRemainder=0;
        bool playing=false;
        static void callback(void* ptr, Uint8* stream, int length)
        {
            auto& m=*static_cast<Mixer*>(ptr);
            std::memset(stream,0,length);
            m.playing=false;
            for(auto& c: m.channels)
            {
                auto count=std::min(c.pending(),std::size_t(length)/sizeof(short));
                if(!count) continue;
                m.playing=true;
                auto* from=reinterpret_cast<const Uint8*>(c.samples.data()+c.offset);
                SDL_MixAudioFormat(stream,from,AUDIO_S16SYS,count*sizeof(short),SDL_MIX_MAXVOLUME);
                c.offset+=count;
            }
            if(m.noise.pending()) m.playing=true;
            m.noise.Mix(reinterpret_cast<short*>(stream),length/(2*sizeof(short)));
        }
        void open(bool interactive)
        {
            if(device) return;
            if(SDL_InitSubSystem(SDL_INIT_AUDIO)<0) B_ERROR(68);
            SDL_AudioSpec want{};
            want.freq=GetRate();
            want.channels=2;
            want.format=AUDIO_S16SYS;
            // A foreground PLAY waits through the final SDL callback.
            // Smaller buffers bound the silent tail between statements.
            want.samples=interactive ? 128 : 512;
            want.callback=callback;
            want.userdata=this;
            device=SDL_OpenAudioDevice(nullptr,0,&want,nullptr,0);
            if(!device) { SDL_QuitSubSystem(SDL_INIT_AUDIO); B_ERROR(68); }
            SDL_PauseAudioDevice(device,0);
        }
        std::size_t pending() const
        {
            std::size_t n=2*noise.pending();
            for(auto& c:channels) n=std::max(n,c.pending());
            return n;
        }
        std::size_t addChannel(bool stereo, bool align = true)
        {
            open(!align);
            Guard lock(device);
            channels.push_back({stereo,std::vector<short>(align ? pending() : 0),0});
            return channels.size()-1;
        }
    public:
        ~Mixer()
        {
            if(!device) return;
            SDL_CloseAudioDevice(device);
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
        }
        unsigned GetRate() const { return 44100; }
        std::size_t GetMonoChannel() { return addChannel(false); }
        std::size_t GetIndependentMonoChannel() { return addChannel(false,false); }
        std::size_t GetStereoChannel() { return addChannel(true); }
        void AddNoise(int mode, int volume, std::uint64_t duration)
        {
            open(true);
            auto scaled = duration*GetRate() + noiseRemainder;
            noiseRemainder = scaled%PITrate;
            Guard lock(device);
            noise.QueueNoise(mode,volume,scaled/PITrate);
        }
        void AddSamples(std::size_t id, const short* data, std::size_t frames,
                        const std::vector<NoisePlayer::Pitch>& pitch = {})
        {
            if(id>=channels.size()) B_ERROR(51);
            Guard lock(device);
            auto& c=channels[id];
            noise.QueuePitch(c.pending()/2,pitch);
            if(c.offset && c.offset>=c.pending())
            {
                c.samples.erase(c.samples.begin(),c.samples.begin()+c.offset);
                c.offset=0;
            }
            if(c.stereo) c.samples.insert(c.samples.end(),data,data+2*frames);
            else
            {
                auto pos = c.samples.size();
                c.samples.resize(pos+2*frames);
                for(std::size_t i=0; i<frames; ++i)
                    c.samples[pos+2*i] = c.samples[pos+2*i+1] = data[i];
            }
        }
        std::size_t QueuedFrames(std::size_t id)
        {
            Guard lock(device);
            return channels.at(id).pending()/2;
        }
        void ClearPlayChannel(std::size_t id)
        {
            Guard lock(device);
            auto& c = channels.at(id);
            c.samples.clear();
            c.offset = 0;
            noise.ClearPitch();
        }
        std::size_t GetMaxQueueBytes()
        {
            if(!device) return 0;
            Guard lock(device);
            return pending()*sizeof(short);
        }
        double GetMaxQueueSeconds() { return GetMaxQueueBytes()/double(4*GetRate()); }
        bool busy()
        {
            if(!device) return false;
            Guard lock(device);
            return playing || pending()!=0;
        }
    };
    static Mixer mixer;
    [[maybe_unused]] void WaitSound()
    {
        while(mixer.busy())
        {
            B_ServiceUI();
            SDL_Delay(mixer.GetMaxQueueBytes() > 4096 ? 5 : 1);
        }
    }
