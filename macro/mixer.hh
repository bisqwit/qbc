#include <SDL.h>
#include <algorithm>
#include <vector>
#include <cstring>
#include "macro/ui_service.hh"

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
        }
        void open()
        {
            if(device) return;
            if(SDL_InitSubSystem(SDL_INIT_AUDIO)<0) B_ERROR(68);
            SDL_AudioSpec want{};
            want.freq=GetRate();
            want.channels=2;
            want.format=AUDIO_S16SYS;
            want.samples=512;
            want.callback=callback;
            want.userdata=this;
            device=SDL_OpenAudioDevice(nullptr,0,&want,nullptr,0);
            if(!device) { SDL_QuitSubSystem(SDL_INIT_AUDIO); B_ERROR(68); }
            SDL_PauseAudioDevice(device,0);
        }
        std::size_t pending() const
        {
            std::size_t n=0;
            for(auto& c:channels) n=std::max(n,c.pending());
            return n;
        }
        std::size_t addChannel(bool stereo, bool align = true)
        {
            open();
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
        void AddSamples(std::size_t id, const short* data, std::size_t frames)
        {
            if(id>=channels.size()) B_ERROR(51);
            Guard lock(device);
            auto& c=channels[id];
            if(c.offset && c.offset>=c.pending())
            {
                c.samples.erase(c.samples.begin(),c.samples.begin()+c.offset);
                c.offset=0;
            }
            if(c.stereo) c.samples.insert(c.samples.end(),data,data+2*frames);
            else for(std::size_t i=0;i<frames;++i)
            {
                c.samples.push_back(data[i]);
                c.samples.push_back(data[i]);
            }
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
    void WaitSound()
    {
        while(mixer.busy())
        {
            B_ServiceUI();
            SDL_Delay(5);
        }
    }
