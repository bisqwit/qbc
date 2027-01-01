#!/usr/bin/env python3
"""Exercise the actual generated PLAY and NOISE runtime without a sound card.

Run from the source directory with python3 tests/qbc-audio.py ./qbc
"""
import argparse
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import tempfile


def replace_once(text, old, new):
    if text.count(old) != 1:
        raise RuntimeError(f"generated runtime changed at {old!r}")
    return text.replace(old, new)


PROBE = r"""
#include <cassert>
#include <cstdio>

int main(int argc, char **argv)
{
    B_LibInit(argc,argv);
    // One oscillator enters the rest after an odd number of half periods.
    // Two simultaneous attacks must still reinforce one another.
    std::vector<short> a,b;
    SquareWavePlayer one(PITrate),two(PITrate);
    one.SetVolume(12);
    two.SetVolume(12);
    one.Generate(440,1000,&a);
    two.Generate(0,1000,&b);
    one.Generate(0,PITrate/8,&a);
    two.Generate(0,PITrate/8,&b);
    a.clear();
    b.clear();
    one.Generate(440,PITrate/8,&a);
    two.Generate(440,PITrate/8,&b);
    assert(a.size()==b.size() && a.size()>5000);
    double l=0,r=0,dot=0;
    for(std::size_t i=50;i<a.size();++i)
    {
        l+=double(a[i])*a[i];
        r+=double(b[i])*b[i];
        dot+=double(a[i])*b[i];
    }
    assert(l>0 && r>0 && dot>0.99*std::sqrt(l*r));
    std::puts("PASS unison after rests");

    // Pitch and gain are tested independently of the song and host volume.
    auto measure=[](const char* command, bool tandy) {
        PlayParser player;
        player.Feed(command);
        std::vector<short> pcm;
        player.Flush(pcm,nullptr,tandy);
        assert(std::abs(double(pcm.size())-44100)<=1);
        double energy=0;
        int first=-1,last=0,edges=0;
        for(int i=128; i<int(pcm.size()); ++i)
        {
            energy+=double(pcm[i])*pcm[i];
            if(pcm[i-1]<0 && pcm[i]>=0)
            {
                if(first<0) first=i;
                last=i; ++edges;
            }
        }
        assert(edges>2);
        return std::make_pair(44100.0*(edges-1)/(last-first),std::sqrt(energy/(pcm.size()-128)));
    };
    auto plain=measure("MLT60O2A",false);
    auto high=measure("MLT60V15O2A",true);
    auto low=measure("MLT60V10N34",true);
    assert(std::abs(plain.first-440)<0.3);
    assert(std::abs(high.first-3579545.0/(32*254))<0.2);
    assert(std::abs(high.first-low.first)<0.05);
    assert(std::abs(20*std::log10(high.second/low.second)-10)<0.1);
    assert(high.second>5000 && high.second<5700);
    std::printf("PASS pitch %.2f / %.2f Hz, Tandy gain %.2f dB, RMS %.1f\n",
                plain.first, high.first, 20*std::log10(high.second/low.second), high.second);

    auto drain=[] {
        std::size_t n=mixer.GetMaxQueueBytes()/4;
        std::vector<short> data(n*2);
        // Use uneven callback lengths to catch boundary-dependent state.
        for(std::size_t i=0;i<n;i+=317)
            Mixer::callback(&mixer,reinterpret_cast<Uint8*>(&data[2*i]),
                            4*std::min<std::size_t>(317,n-i));
        assert(mixer.GetMaxQueueBytes()==0);
        return data;
    };
    auto rises=[](const std::vector<short>& data) {
        int count=0;
        for(std::size_t i=2;i<data.size();i+=2)
        {
            assert(data[i]==data[i+1]);
            if(data[i]>5000 && data[i-2]<=5000) ++count;
        }
        return count;
    };
    B_StmtNOISE(3,15,7);
    auto startup=drain();
    assert(startup.size()==2*16955 && rises(startup)==2);

    // Keep the third voice inaudible so only the noise clock is measured.
    auto tone=[] { B_StmtPLAY("MBT120P8","P8","V0T120L8N34"); };
    B_StmtNOISE(3,15,7);
    tone();
    auto first=drain();
    tone();
    B_StmtNOISE(3,15,7);
    auto second=drain();
    assert(rises(first)==11 && rises(second)==11);
    // Fractional tick carry can add one stereo frame on the next call.
    assert(first.size()==2*16955 && second.size()==2*16956);
    // Reprogramming the noise register resets its sequence but does not
    // restart the divider. Compare rates here, not absolute phase.
    std::puts("PASS periodic noise at startup and both submission orders");

    auto render=[](int mode, unsigned hz, int chunk) {
        NoisePlayer chip(44100);
        chip.QueueNoise(mode,15,44100);
        chip.QueuePitch(22050,{{0,hz}});
        std::vector<short> data(88200);
        for(int i=0;i<44100;i+=chunk)
            chip.Mix(&data[2*i],std::min(chunk,44100-i));
        assert(!chip.pending());
        return data;
    };
    for(int m=0;m<8;++m)
    {
        auto slow=render(m,220,44100);
        auto fast=render(m,880,44100);
        assert(slow==render(m,220,511));
        assert(rises(slow)>0);
        assert(std::equal(slow.begin(),slow.begin()+44100,fast.begin()));
        assert((slow!=fast)==((m&3)==3));
    }
    std::puts("PASS all noise modes, mid-buffer clock changes and callback boundaries");
    // Independent serial model. Index transitions in master clocks,
    // accumulating a 15-stage ring with a two-stage output delay.
    // TI SN76496 noise tables, MAME sn76496.cpp (SN76496, not Sega).
    for(int m=0;m<8;++m)
    {
        SN76496 chip(44100);
        chip.Poke(0xc3); chip.Poke(0x10);  // channel 2 divider = 259
        chip.Poke(0xe0 | m);
        chip.Poke(0xf0);
        unsigned divider=259, mode=m, ring=1u<<14, delay=0, high=0;
        unsigned long long next=16ull*44100;
        for(int i=0;i<44100;++i)
        {
            if(i==1301)
            {
                chip.Poke(0xc1); chip.Poke(0x02);
                divider=33;
            }
            if(i==8219 || i==17321)
            {
                if(i==17321) mode^=7;
                chip.Poke(0xe0 | mode);
                ring=1u<<14;
                delay=0;
            }
            if(i==22418)
            {
                chip.Poke(0xc0); chip.Poke(0);
                divider=1024;
            }
            if(i==31500) chip.Poke(0xff);
            if(i==33911) chip.Poke(0xf0);
            auto t=3579545ull*i;
            auto stop=t+3579545;
            unsigned long long area=0;
            while(next<=stop)
            {
                area+=(next-t)*high;
                t=next;
                unsigned bit=ring&1;
                if(mode & 4) bit^=(ring>>1)&1;
                delay=(delay<<1) | (ring&1);
                high=(delay>>1)&1;
                ring=(ring>>1) | (bit<<14);
                unsigned clocks=(mode&3)==3 ? 32*divider : (512u<<(mode&3));
                next+=44100ull*clocks;
            }
            area+=(stop-t)*high;
            int expected=(i>=31500 && i<33911) ? 0 : int(area*10922/3579545);
            assert(chip.sample()==expected);
        }
    }
    std::puts("PASS 352800 sample comparisons against the serial noise model");
    // This device is paused. A time-based wait here would hang the test.
    B_StmtPLAY("MBT32P1");
    assert(std::abs(double(mixer.GetMaxQueueBytes()/4)-7.5*44100)<2);
    assert(B_FuncPLAY(0)==1);
    B_StmtPLAY("P1");
    assert(std::abs(double(mixer.GetMaxQueueBytes()/4)-15*44100)<2);
    ResetPlayState();
    assert(!Background && mixer.GetMaxQueueBytes()==0);

    B_StmtPLAY("MBMNT120L8"+std::string(16,'A'));
    assert(Player::Capacity==32 && play_queue.starts[0].size()==32);
    assert(B_FuncPLAY(0)==16);
    short frame[2]={};
    Mixer::callback(&mixer,reinterpret_cast<Uint8*>(frame),sizeof frame);
    assert(B_FuncPLAY(1)==15);
    drain();
    assert(B_FuncPLAY(0)==0);
    B_StmtPLAY("P8N0");
    assert(B_FuncPLAY(0)==2);
    ResetPlayState();
    std::puts("PASS PLAY(n) excludes the sounding note and articulation gaps");

    // Fill each voice independently, then force a refill. Use the UI hook
    // to consume a known number of frames only when all slots are occupied.
    const std::string full = "MBMLT120L64"+std::string(Player::Capacity,'A');
    B_StmtPLAY(full,full,full);
    assert(play_queue.starts[0].size()==Player::Capacity);
    assert(B_FuncPLAY(123)==32);
    static unsigned calls = 0;
    B_VideoPump=[](bool) {
        if(play_queue.starts[0].size()!=Player::Capacity) return;
        assert(++calls==1);
        B_VideoPump=nullptr;
        short data[2]={};
        Mixer::callback(&mixer,reinterpret_cast<Uint8*>(data),sizeof data);
    };
    B_StmtPLAY("P64");
    B_VideoPump=nullptr;
    assert(calls==1);
    auto n=(Player::Capacity+1)*44100.0/32;
    assert(std::abs(double(drain().size()/2)+1-n)<2);
    ResetPlayState();
    std::puts("PASS long MB, queue capacity, refill and CLEAR");

    // Cross both the record limit and the PCM staging boundary with
    // different lengths. Compare the mixed stream with the same voices
    // rendered independently. Drain only through the paused SDL callback.
    const std::string lead = "MBMLT120L64"+std::string(160,'A');
    const std::string hold = "MLT60P1";
    const std::string third = "MST120V9L32"+std::string(90,'A');
    std::vector<short> expected;
    for(const auto& command : {lead,hold,third})
    {
        PlayParser p;
        p.Feed(command);
        std::vector<short> voice;
        p.Flush(voice,nullptr,true);
        if(voice.size()>expected.size()) expected.resize(voice.size());
        for(std::size_t i=0; i<voice.size(); ++i)
            expected[i]=short(std::clamp(int(voice[i])+expected[i],-32768,32767));
    }
    static std::vector<short> actual;
    B_VideoPump=[](bool) {
        auto n=std::min<std::size_t>(997,mixer.GetMaxQueueBytes()/4);
        if(!n) return;
        auto at=actual.size();
        actual.resize(at+2*n);
        Mixer::callback(&mixer,reinterpret_cast<Uint8*>(&actual[at]),4*n);
    };
    B_StmtPLAY(lead,hold,third);
    while(mixer.GetMaxQueueBytes()) B_ServiceUI();
    B_VideoPump=nullptr;
    assert(actual.size()==2*expected.size());
    for(std::size_t i=0; i<expected.size(); ++i)
        assert(actual[2*i]==expected[i] && actual[2*i+1]==expected[i]);
    std::puts("PASS mixed voices across multiple refills");
    B_LibDone();
}
"""


def test(qbc, work):
    env = dict(os.environ, TMPDIR=work, SDL_AUDIODRIVER="dummy", SDL_VIDEODRIVER="dummy")
    (work / "probe.bas").write_text('PLAY "P64"\nPRINT PLAY(0)\nNOISE 4,0,1\n')
    src = subprocess.check_output([qbc, "-EE", "probe.bas"], cwd=work, env=env).decode("latin1")
    src = replace_once(src, "int main(", "int unused_main(")
    src = replace_once(src, "class Mixer\n    {", "class Mixer\n    {\n    public:")
    src = replace_once(src, "SDL_PauseAudioDevice(device,0);", "SDL_PauseAudioDevice(device,1);")
    (work / "probe.cc").write_bytes((src + PROBE).encode("latin1"))
    flags = ["-lSDL2"]
    if shutil.which("sdl2-config"):
        flags = shlex.split(subprocess.check_output(["sdl2-config", "--cflags", "--libs"], text=True))
    elif shutil.which("pkg-config") and subprocess.call(["pkg-config", "--exists", "sdl2"]) == 0:
        flags = shlex.split(subprocess.check_output(["pkg-config", "--cflags", "--libs", "sdl2"], text=True))
    cxx = shlex.split(os.environ.get("CXX", "c++"))
    subprocess.run(cxx + ["-std=c++26", "probe.cc", "-o", "probe"] + flags,
                   cwd=work, env=env, check=True, timeout=90)
    subprocess.run(["./probe"], cwd=work, env=env, check=True, timeout=10)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qbc", type=Path, default=Path("./qbc"), nargs="?")
    with tempfile.TemporaryDirectory() as tmp:
        test(parser.parse_args().qbc.resolve(), Path(tmp))
