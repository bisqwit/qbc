#include <algorithm>
#include <cstdint>
#include <vector>

    // TI SN76496, as distinct from the Sega PSG. The chip receives only
    // register writes. The BASIC queue and its timebase are below.
    // See TI SN76496 tables 1-3 and MAME sn76496.cpp (SN76496 variant).
    class SN76496
    {
        static constexpr unsigned seed = 1u << 16;
        unsigned reg[8] = {0,15,0,15,0,15,0,15};
        unsigned latch = 0, shift = seed;
        unsigned period[4] = {1024,1024,1024,32};
        unsigned count[4] = {};
        unsigned output[4] = {};
        int volume[16] = {};
        unsigned rate, untilTick;

        void tick()
        {
            for(unsigned i=0; i<4; ++i)
            {
                if(count[i] && --count[i]) continue;
                count[i] = period[i];
                if(i < 3)
                {
                    output[i] ^= 1;
                    continue;
                }
                // A 15-stage ring with a delayed output. In periodic mode
                // only the first tap feeds back. White noise XORs both taps.
                unsigned feedback = shift >> 2;
                if(reg[6] & 4) feedback ^= shift >> 3;
                shift = (shift >> 1) | ((feedback & 1) << 16);
                output[3] = shift & 1;
            }
        }
    public:
        static constexpr unsigned Clock = 3579545;
        // Tandy BASIC uses integer Hz and a ten-bit tone counter. Use
        // the same divider for the audible tone and its noise clock.
        static unsigned ToneDivider(unsigned hz)
        {
            return hz ? std::clamp(Clock / 32 / hz,1u,1024u) : 1024u;
        }
        explicit SN76496(unsigned sampleRate) : rate(sampleRate), untilTick(16*rate)
        {
            // Keep QBC's existing gain for the noise channel.
            double out = 32767.0 / 3;
            for(int i=0; i<15; ++i, out/=1.258925412)
                volume[i] = int(out);
        }

        void Poke(unsigned char data)
        {
            if(data & 0x80) latch = (data >> 4) & 7;
            unsigned& r = reg[latch];
            if(latch & 1)
            {
                r = data & 15;
                return;
            }
            if(latch == 6)
            {
                r = data & 7;
                shift = seed;
            }
            else
            {
                r = data & 0x80 ? (r & 0x3f0) | (data & 15)
                                : ((data & 63) << 4) | (r & 15);
                period[latch/2] = r ? r : 1024;
            }
            // Writes change the reload value, never the active countdown.
            unsigned source = reg[6] & 3;
            period[3] = source == 3 ? 2 * period[2] : 32u << source;
        }

        int sample()
        {
            // Integrate over the exact fraction of this frame spent at
            // each output level. Keep the master clock running while muted.
            unsigned left = Clock;
            std::uint64_t total = 0;
            while(left)
            {
                unsigned span = std::min(left,untilTick);
                unsigned level = 0;
                for(unsigned i=0; i<4; ++i)
                    if(output[i]) level += volume[reg[2*i+1]];
                total += std::uint64_t(level) * span;
                left -= span;
                untilTick -= span;
                if(!untilTick)
                {
                    tick();
                    untilTick = 16*rate;
                }
            }
            return int(std::min<std::uint64_t>(32767,total/Clock));
        }
    };

    // PLAY and NOISE may be queued in either order. PLAY already renders
    // its tones, so their chip attenuators stay muted. Only the frequency
    // register of tone 2 is needed for the two variable-clock noise sources.
    class NoisePlayer
    {
        SN76496 chip;
        using Frame = std::uint64_t;
    public:
        struct Pitch { Frame frame; unsigned hz; };
    private:
        struct Command { Frame frame; int mode, volume; };
        // Only the producer grows or compacts these queues. The audio
        // callback consumes events by advancing an index under SDL's lock.
        template<class Event>
        struct Queue
        {
            std::vector<Event> events;
            std::size_t next = 0;
            void push(Event event)
            {
                if(next && next >= events.size()-next)
                {
                    events.erase(events.begin(),events.begin()+next);
                    next = 0;
                }
                events.push_back(event);
            }
            bool due(Frame frame) const
            {
                return next < events.size() && events[next].frame <= frame;
            }
            Event pop() { return events[next++]; }
        };
        Queue<Command> noise;
        Queue<Pitch> pitch;
        Frame now = 0, end = 0;
        bool running = false;
    public:
        explicit NoisePlayer(unsigned rate) : chip(rate) {}
        void QueueNoise(int m, int v, Frame frames)
        {
            if(!frames) return;
            end = std::max(end,now);
            noise.push({end,m,v});
            end += frames;
        }
        void ClearPitch() { pitch = {}; }
        void QueuePitch(Frame delay, const std::vector<Pitch>& changes)
        {
            for(auto p : changes)
                if(p.hz) pitch.push({now + delay + p.frame,p.hz});
        }
        Frame pending() const { return end > now ? end-now : 0; }

        void Mix(short* stereo, std::size_t frames)
        {
            for(; frames; --frames,++now,stereo+=2)
            {
                while(pitch.due(now))
                {
                    unsigned n = SN76496::ToneDivider(pitch.pop().hz);
                    chip.Poke(0xc0 | (n & 15));
                    chip.Poke((n >> 4) & 63);
                }
                if(noise.due(now))
                {
                    auto cmd = noise.pop();
                    chip.Poke(0xe0 | cmd.mode);
                    chip.Poke(0xff ^ cmd.volume);
                    running = true;
                }
                else if(now == end && running)
                    chip.Poke(0xff);
                if(!running) continue;
                int value = chip.sample();
                for(int ch=0; ch<2; ++ch)
                    stereo[ch] = short(std::min(32767,stereo[ch]+value));
            }
        }
    };
