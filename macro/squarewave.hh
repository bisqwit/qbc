#include "macro/mixer.hh"
#include "macro/Blip_Buffer.hh"

    static constexpr unsigned long PITrate = 0x1234DD;

    class SquareWavePlayer
    {
    private:
        Blip_Buffer                       Blip;
        Blip_Synth<blip_high_quality,100> Synth;
        blip_time_t time = 0;
        int amplitude = -1;

        unsigned long running_rate;
        std::size_t sound_channel = std::size_t(-1);
    public:
        SquareWavePlayer(unsigned long rate): running_rate(rate)
        {
            // The longest SOUND that can be processed is 65535 ticks,
            // which equals to about 1 hour.
            // For sake of convenience, we quantize it to about 0.05 seconds.
            Blip.set_sample_rate(mixer.GetRate(), 1000);
            Blip.clock_rate(running_rate);
            Synth.output(&Blip);
            Synth.volume(100);
        }

        void SetVolume(int n) // range: 0..100. Default: 100
        {
            Synth.volume(n);
        }

        void FlushAudio(std::vector<short>* output)
        {
            long count = Blip.samples_avail();
            if(count <= 0) [[likely]] return;

            std::vector<short> scratch;
            auto& audio = output ? *output : scratch;
            auto pos = audio.size();
            audio.resize(pos+count);
            Blip.read_samples(audio.data()+pos,count);
            if(!output) mixer.AddSamples(GetMixerHandle(),audio.data(),audio.size());
        }

        void Generate(int freq, blip_time_t duration, std::vector<short>* output=nullptr) // Duration in PIT ticks: running_rate ticks per second. 0=generate pause.
        {
            // A rest stops the oscillator at the boundary. Never schedule
            // an edge half a rest later or carry it into the next attack.
            if(!freq)
            {
                Synth.update(0,0);
                time = 0;
            }
            const blip_time_t period = freq ? running_rate/freq : 0;
            while(duration>0)
            {
                auto chunk = std::min<blip_time_t>(duration,running_rate/8);
                if(freq)
                {
                    while(time<chunk)
                    {
                        Synth.update(time,amplitude);
                        time += amplitude<0 ? period/2 : period-period/2;
                        amplitude = -amplitude;
                    }
                    time -= chunk;
                }
                Blip.end_frame(chunk);
                FlushAudio(output);
                duration -= chunk;
                B_ServiceUI();
            }
        }

        std::size_t GetMixerHandle()
        {
            if(sound_channel == std::size_t(-1)) [[unlikely]]
                sound_channel = mixer.GetMonoChannel();

            return sound_channel;
        }
    };
