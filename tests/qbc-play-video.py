#!/usr/bin/env python3
"""Headless PLAY timing and resize checks. Run with python3 tests/qbc-play-video.py ./qbc."""
import argparse
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import tempfile


def run(cmd, work, timeout=90):
    env = dict(os.environ, TMPDIR=work, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
    p = subprocess.run(cmd, cwd=work, env=env, stdin=subprocess.DEVNULL, capture_output=True,
                       timeout=timeout)
    if p.returncode:
        raise RuntimeError(f"{cmd[0]} returned {p.returncode}\n{p.stderr.decode(errors='replace')[-1600:]}")
    return p.stdout


def build(src, work):
    flags = ["-lSDL2"]
    if shutil.which("sdl2-config"):
        flags = shlex.split(run(["sdl2-config","--cflags","--libs"],work).decode())
    elif shutil.which("pkg-config") and subprocess.call(["pkg-config","--exists","sdl2"])==0:
        flags = shlex.split(run(["pkg-config","--cflags","--libs","sdl2"],work).decode())
    (work/"test.cc").write_bytes(src.encode("latin1"))
    run(shlex.split(os.environ.get("CXX","c++"))+["-std=c++26","test.cc","-o","test"]+flags,work)
    return run(["./test"],work,15)


def replace_once(src, before, after):
    if src.count(before)!=1:
        raise RuntimeError("generated code changed, missing unique test hook: "+before)
    return src.replace(before,after)


def fixture(qbc, work):
    # Exercise the BASIC loop, DATA and parser. Keep articulation lengths but
    # silence all notes, count drum ticks and skip the audio device entirely.
    path = Path(__file__).resolve().parents[1]/"testcases"/"mm2.bas"
    src = run([qbc,"-EE",path],work).decode("latin1")
    src = replace_once(src,"tmp.note     = notenum;", "tmp.note = 0;")
    src = replace_once(src,"class Player: private SquareWavePlayer", """
    static int section=0, ticks=0;
    static long long total_frames[3]={};
    class Player: private SquareWavePlayer""")
    src = replace_once(src,"mixer.AddNoise(mode, volume, duration * 65536ULL);",
                       "ticks+=duration;")
    src = replace_once(src,"longest = std::max(longest,voice.size());", """
        total_frames[&player-play_parsers]+=voice.size();
        longest = std::max(longest,voice.size());""")
    src = replace_once(src,"if(!mix.empty())",r"""
        if(!mix.empty()) {
            ++section;
            queue.Clear(); // the test bypasses the mixer and consumes the entire block
            long long expected=std::llround(section*44100.0*240/138);
            if(ticks!=31 || mix.size()<76695 || mix.size()>76696) std::exit(11);
            ticks=0;
            for(auto n:total_frames) if(std::abs(n-expected)>1) {
                std::fprintf(stderr,"section %d: %lld vs %lld frames\n",section,n,expected);
                std::exit(12);
            }
            if(section==56) { std::puts("timing-ok"); std::exit(0); }
            return;
        }
        if(!mix.empty())""")
    if not build(src,work).endswith(b"timing-ok\n"):
        raise RuntimeError("fixture did not finish")
    print("PASS mm2.bas, 56 sections, all 168 voice totals within one output frame")


def clocks(qbc, work):
    # Test the two optional clocks on the output sample timeline. Neither
    # sleep duration nor the SDL dummy driver's wall clock is a reference.
    (work/"clock.bas").write_text('PLAY "P4"\n')
    src = run([qbc,"-EE","clock.bas"],work).decode("latin1")
    src = replace_once(src,"int main(","int unused_main(")
    src = replace_once(src,"SDL_PauseAudioDevice(device,0);","SDL_PauseAudioDevice(device,1);")
    src = "#define QBC_PLAY_PC_TIMING\n#define QBC_PLAY_TANDY_TIMING\n" + src
    src += r"""
#include <cassert>
int main(int argc, char **argv)
{
    B_LibInit(argc,argv);
    using Timing = PlayParser::Timing;
    auto frames = [](Timing timing, const std::string& text) {
        PlayParser player;
        player.timing = timing;
        player.Feed(text);
        std::vector<short> audio;
        player.Flush(audio,nullptr,timing == Timing::Tandy);
        return double(audio.size());
    };
    auto pc = [&](const char* command, int irqs) {
        assert(std::abs(frames(Timing::PC,command) - irqs*2048.0*44100/PITrate)<=1);
    };
    pc("MLT120P4",300);
    pc("MNT120L4A",299);
    pc("MNT120L4A..",523);
    pc("MNT255L64A",6);
    pc("MST255L64A",5);
    pc("MLT255L64A",7);

    // Independent Tandy GW-BASIC TIMER readings over 96 events each.
    struct Row { const char* mode; int steps; double observed; };
    const Row grid[] = {
        {"MLT136L16",22,10.54688}, {"MLT137L16",21,10.10156},
        {"MLT138L16",21,10.04688}, {"MLT142L16",21,10.06250},
        {"MLT143L16",20,9.609375}, {"MLT149L32",10,4.78125},
        {"MLT150L32",10,4.828125}, {"MLT151L32",9,4.28125},
        {"MLT138L8",43,20.66406}, {"MST138L8",42,20.09375}
    };
    for(auto row : grid)
    {
        auto n = frames(Timing::Tandy,row.mode+std::string(96,'A'));
        auto tick = 65536.0/PITrate;
        assert(std::abs(n-96*row.steps*tick/11*44100)<=1);
        assert(std::abs(n/44100-row.observed)<tick);
    }
    // Same muted voice with staccato must still take two records.
    assert(frames(Timing::Tandy,"MST138V0L8A")==frames(Timing::Tandy,"MST138L8A"));
    B_StmtPLAY("MBT120P16");
    auto n = 75*2048.0*44100/PITrate;
    assert(std::abs(mixer.GetMaxQueueBytes()/4.0-n)<=1);
    B_StmtPLAY("MBT120P16","P16");
    n += 25*65536.0*44100/(11*PITrate);
    assert(std::abs(mixer.GetMaxQueueBytes()/4.0-n)<=2);
    std::puts("PASS PC speaker IRQs, 10 Tandy timing rows, muted articulation and mode selection");
    B_LibDone();
}
"""
    print(build(src,work).decode().strip())


def errors(qbc, work):
    # Compile through qbc's normal path, including ON ERROR and VARPTR$.
    (work/"errors.bas").write_text('''ON ERROR GOTO caught
PLAY "MFT255L64O2"
PLAY "T0"
PLAY "L0"
PLAY "O7"
PLAY "V101"
PLAY "P"
PLAY "P64P0"
PLAY "P65"
PLAY "P64","P64","P64","P64"
PLAY "N9999999999999999"
NOISE 8,0,1
NOISE 0,-1,1
NOISE 0,1,-1
PRINT "ok"
n%=64
PLAY "MFT255P=" + VARPTR$(n%)
s$="P64"
PLAY "X" + VARPTR$(s$)
PRINT "done"
END
caught:
PRINT ERR
RESUME NEXT
''')
    run([qbc,"errors.bas","-o","errors"],work)
    out = run(["./errors"],work,5)
    if out.split() != [b"5"]*11 + [b"ok",b"done"]:
        raise RuntimeError(f"unexpected PLAY error handling: {out!r}")
    print("PASS ON ERROR, bounds, foreground rests and VARPTR$")


def devices(qbc, work):
    # Force inclusion of just the required runtime pieces.
    (work/"probe.bas").write_text('SCREEN 13\n_DISPLAY\nNOISE 4,0,1\nPLAY "P4"\n')
    src = run([qbc,"-EE","probe.bas"],work).decode("latin1")
    src = replace_once(src,"int main(","int unused_main(")
    # Hold the dummy device paused while measuring exact queued frames.
    src = replace_once(src,"SDL_PauseAudioDevice(device,0);","SDL_PauseAudioDevice(device,1);")
    src += r"""
#include <cassert>
int main(int argc, char **argv)
{
    B_LibInit(argc,argv);
    std::vector<short> audio;
    auto length = [&](const char* command, double seconds) {
        PlayParser p;
        audio.clear();
        p.Feed(command);
        p.Flush(audio);
        assert(std::abs(double(audio.size())-44100*seconds)<=1);
    };
    length("MLT120L4C.",.75);
    length("MNT120L4C..",.875);
    length("MST120L4N0..",.875);
    length("T120P4...",.9375);
    length("T32L1P1.",11.25);
    for(short sample:audio) assert(!sample);
    B_StmtNOISE(4,0,1);
    B_StmtPLAY("MBT120P8","MBT120P16","MBT120P32");
    // All three share an onset with the earlier NOISE and stop at 1/4 s.
    assert(std::abs(double(mixer.GetMaxQueueBytes()/4)-11025)<=1);
    B_StmtPLAY("P16","P16","P16");
    assert(std::abs(double(mixer.GetMaxQueueBytes()/4)-16537.5)<=1);
    std::puts("PASS dots, articulation, rests, PLAY/NOISE overlap and queue length");

    assert(QBVideo::initialScale(320,200,2560,1600)==5);
    B_StmtSCREEN(13);
    auto* window=B_Video.window;
    assert(SDL_GetWindowFlags(window)&SDL_WINDOW_RESIZABLE);
    for(int y=0;y<200;++y)
        CurScreen->Hline(y,0,319,15);
    B_Video.pump(true, true);
    auto check=[&](int w,int h,int x0,int y0,int width,int height) {
        SDL_SetWindowSize(window,w,h);
        B_ServiceUI(true);
        assert(CurScreen->GraphicsDimensions==std::make_pair(320,200));
        assert(CurScreen->GetPixel(319,199)==15);
        SDL_Surface* dest=SDL_GetWindowSurface(window);
        assert(dest && dest->w==w && dest->h==h);
        std::vector<Uint32> pixels(w*h);
        assert(SDL_ConvertPixels(w,h,dest->format->format,dest->pixels,dest->pitch,
                                 SDL_PIXELFORMAT_RGB888,pixels.data(),w*4)==0);
        for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
            bool inside=x>=x0 && x<x0+width && y>=y0 && y<y0+height;
            assert((pixels[y*w+x]&0xffffffu)==(inside ? 0xffffffu : 0));
        }
    };
    check(1600,1000,0,0,1600,1000);
    check(800,600,0,50,800,500);
    check(900,400,130,0,640,400);
    check(160,100,0,0,160,100);
    check(377,313,0,39,377,235);
    B_Stmt_DISPLAY();
    CurScreen->Hline(0,0,319,0);
    B_ServiceUI(true);
    assert(B_Video.frame[0]==0xffffff && CurScreen->dirty);
    // A window resize must not present unfinished graphics.
    check(400,250,0,0,400,250);
    check(377,313,0,39,377,235);
    B_Stmt_DISPLAY();
    assert(B_Video.frame[0]==0 && !CurScreen->dirty);
    B_StmtSCREEN(9);
    assert(!B_Video.manual);
    int w,h;
    SDL_GetWindowSize(window,&w,&h);
    assert(w==377 && h==313);
    assert(CurScreen->GraphicsDimensions==std::make_pair(640,350));
    std::puts("PASS scale, resize, borders, downscaling, mode switch");
    B_LibDone();
}
"""
    print(build(src,work).decode().strip())


if __name__=="__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qbc",type=Path,default=Path("./qbc"),nargs="?")
    compiler = parser.parse_args().qbc.resolve()
    with tempfile.TemporaryDirectory() as tmp:
        fixture(compiler,Path(tmp))
        clocks(compiler,Path(tmp))
        devices(compiler,Path(tmp))
        errors(compiler,Path(tmp))
