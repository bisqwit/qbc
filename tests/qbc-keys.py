#!/usr/bin/env python3
"""Exercise terminal input, SDL2 key events and SCREEN 9 sprite capture."""
import argparse
import os
from pathlib import Path
import pty
import select
import shlex
import shutil
import subprocess
import tempfile
import time
import termios
import signal

KEYS = """FOR i% = 1 TO 6
DO
k$ = INKEY$
LOOP WHILE k$ = ""
SELECT CASE k$
CASE CHR$(0) + "H": PRINT "up"
CASE CHR$(0) + "P": PRINT "down"
CASE CHR$(0) + "M": PRINT "right"
CASE CHR$(0) + "K": PRINT "left"
CASE CHR$(27): PRINT "escape"
CASE ELSE: PRINT k$
END SELECT
NEXT
"""
# Queue real SDL events immediately after the generated SCREEN call. Check
# that polling port 60h first did not consume the logical input, and vice versa.
EVENTS = """
for (int key : {SDLK_UP, SDLK_DOWN, SDLK_RIGHT, SDLK_LEFT, SDLK_KP_8, SDLK_ESCAPE})
    for (auto type : {SDL_KEYDOWN, SDL_KEYUP})
    {
        SDL_Event e{};
        e.type=type;
        e.key.keysym.sym=key;
        if(SDL_PushEvent(&e)!=1) std::abort();
    }
"""


def run(cmd, **kwargs):
    p = subprocess.run(cmd, capture_output=True, timeout=90, **kwargs)
    if p.returncode:
        raise RuntimeError(f"{cmd[0]} returned {p.returncode}: {p.stderr.decode(errors='replace')[:2500]}")
    return p.stdout


def terminal(qbc):
    Path("keys.bas").write_text('t$=INKEY$\nPRINT "ready"\n' + KEYS +
                                'PRINT "line"\nLINE INPUT s$\nPRINT s$\nt$=INKEY$\n')
    run([qbc, "keys.bas", "-o", "keys"])
    master, slave = pty.openpty()
    try:
        original = termios.tcgetattr(slave)
        flags = termios.ICANON | termios.ECHO
        if original[3] & flags != flags:
            raise RuntimeError("expected an ordinary echoing terminal")
        with subprocess.Popen(["./keys"], stdin=slave, stdout=subprocess.PIPE) as p:
            try:
                if not select.select([p.stdout], [], [], 4)[0] or p.stdout.readline()!=b"ready\n":
                    raise RuntimeError("no readiness marker")
                if termios.tcgetattr(slave)[3] & flags:
                    raise RuntimeError("input mode restored between INKEY$ polls")
                os.write(master, b"\x1b")
                time.sleep(.005)
                os.write(master, b"[A\x1bOB\x1b[1;5C\x1b[Dz\x1b")
                deadline = time.monotonic()+4
                while termios.tcgetattr(slave)[3] & flags != flags:
                    if time.monotonic()>deadline or p.poll() is not None:
                        raise RuntimeError("canonical mode was not restored for LINE INPUT")
                    time.sleep(.005)
                if select.select([master],[],[],0)[0]:
                    raise RuntimeError("unexpected terminal echo: " + repr(os.read(master,256)))
                os.write(master,b"hello\n")
                out, _ = p.communicate(timeout=4)
                if termios.tcgetattr(slave)!=original:
                    raise RuntimeError("terminal still modified after program exit")
                if p.returncode or out.splitlines() != [b"up",b"down",b"right",b"left",b"z",b"escape",b"line",b"hello"]:
                    raise RuntimeError(repr(out))
            finally:
                if p.poll() is None:
                    p.kill()
        with subprocess.Popen(["./keys"], stdin=slave, stdout=subprocess.PIPE) as p:
            try:
                if not select.select([p.stdout],[],[],4)[0] or p.stdout.readline()!=b"ready\n":
                    raise RuntimeError("missing ready marker")
                p.terminate()
                if p.wait(timeout=4)!=-signal.SIGTERM or termios.tcgetattr(slave)!=original:
                    raise RuntimeError("SIGTERM did not restore terminal state")
            finally:
                if p.poll() is None:
                    p.kill()
    finally:
        os.close(slave)
        os.close(master)
    print("PASS terminal arrows without echo, split ESC, Escape, LINE INPUT, exit and SIGTERM")


def encoding(qbc):
    # Nibbles prints both the control-range arrow symbols and block graphics.
    values = [24,25,26,27,219,220,223,196,179,132,148,225]
    payload = "+".join(f"CHR$({v})" for v in values)
    Path("cp.bas").write_text(f'''s$={payload}
OPEN "bytes" FOR OUTPUT AS #1
PRINT #1,s$;
CLOSE
LOCATE 1,1
PRINT s$;
IF SCREEN(1,1)=24 AND SCREEN(1,5)=219 THEN PRINT "!";
''')
    for flags, settings in [([], [("C.UTF-8",True),("C",False)]),
                            (["-ftty-cp437"],[("C",True)]),
                            (["-fno-tty-cp437"],[("C.UTF-8",False)])]:
        run([qbc,*flags,"cp.bas","-o","cp"])
        for locale, translate in settings:
            env = dict(os.environ,LC_ALL=locale,TERM="xterm")
            if run(["./cp"],env=env)!=bytes(values):
                raise RuntimeError("redirected output was changed")
            master, slave = pty.openpty()
            try:
                subprocess.run(["./cp"],stdin=subprocess.DEVNULL,stdout=slave,env=env,check=True,timeout=4)
                data = b""
                while select.select([master],[],[],0)[0]:
                    data += os.read(master,4096)
                expected = ("↑↓→←".encode() + bytes(values[4:]).decode("cp437").encode()
                            if translate else bytes(values))
                if data!=b"\x1b[1;1H"+expected+b"!" or Path("bytes").read_bytes()!=bytes(values):
                    raise RuntimeError(repr((flags,locale,data,expected)))
            finally:
                os.close(master)
                os.close(slave)
    print("PASS UTF-8, raw and auto, cursor escapes, SCREEN cells, files and redirection")


def build_sdl(src):
    Path("keys.cc").write_text(src)
    flags = ["-lSDL2"]
    if shutil.which("sdl2-config"):
        flags = shlex.split(run(["sdl2-config","--cflags","--libs"]).decode())
    elif shutil.which("pkg-config") and subprocess.call(["pkg-config","--exists","sdl2"]) == 0:
        flags = shlex.split(run(["pkg-config","--cflags","--libs","sdl2"]).decode())
    run(shlex.split(os.environ.get("CXX","c++")) + ["-std=gnu++20","-pthread","keys.cc","-o","keys"] + flags)


def joypad(qbc, sample):
    # Exercise QBnes's own latch routine without needing a cartridge.
    basic = sample.read_text(encoding="latin1")
    start = basic.index("\nSUB JoyStrobe(")
    Path("keys.bas").write_text("""DECLARE SUB JoyStrobe(BYVAL how AS _UNSIGNED _BYTE)
DIM SHARED joyNext(4) AS _UNSIGNED _BYTE
SCREEN 13
FOR i% = 1 TO 5
  JoyStrobe 1
  PRINT joyNext(0)
NEXT
""" + basic[start:basic.index("\nEND SUB", start)] + "\nEND SUB\n")
    src = run([qbc, "-EE", "keys.bas"]).decode()
    pos = src.index("JOYSTROBE_f(", src.index("void QBmain()\n{"))
    build_sdl(src[:pos] + r"""
    static int poll = 0;
    auto key = [](int sym, Uint32 type, bool repeat=false) {
        SDL_Event e{};
        e.type=type;
        e.key.keysym.sym=sym;
        e.key.repeat=repeat;
        if(SDL_PushEvent(&e)!=1) std::abort();
    };
    switch(++poll) {
        case 1: key(SDLK_RIGHT, SDL_KEYDOWN); break;
        case 3:
            for(int i=0; i<100; ++i) key(SDLK_RIGHT, SDL_KEYDOWN, true);
            key(SDLK_RIGHT, SDL_KEYUP);
            key(SDLK_LEFT, SDL_KEYDOWN);
            key(SDLK_d, SDL_KEYDOWN);
            break;
        case 5:
            key(SDLK_LEFT, SDL_KEYUP);
            key(SDLK_d, SDL_KEYUP);
            break;
    }
""" + src[pos:])
    out = run(["./keys"], stdin=subprocess.DEVNULL,
              env=dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy"))
    if out.split() != b"128 128 65 65 0".split():
        raise RuntimeError(repr(out))
    print("PASS QBnes held arrow, repeat burst, direction change and release")


def sdl(qbc):
    Path("keys.bas").write_text('SCREEN 13\nPRINT INP(&H60)\n' + KEYS +
                                'FOR i% = 1 TO 19\nPRINT INP(&H60)\nNEXT\n')
    src = run([qbc, "-EE", "keys.bas"]).decode()
    pos = src.index("B_StmtSCREEN(", src.index("void QBmain()\n{"))
    pos = src.index("\n", pos)
    build_sdl(src[:pos] + EVENTS + src[pos:])
    out = subprocess.run(["./keys"], stdin=subprocess.DEVNULL, capture_output=True, timeout=5,
                         env=dict(os.environ,SDL_VIDEODRIVER="dummy",SDL_AUDIODRIVER="dummy"))
    words = out.stdout.split()
    codes = [b"224"]
    for n in (72,80,77,75):
        codes.extend([str(n).encode(), b"224", str(128+n).encode(), b"224"])
    codes[-1:] = [b"72",b"200",b"1",b"129"]
    if out.returncode or words != codes[:1] + b"up down right left up escape".split() + codes[1:]:
        raise RuntimeError(repr((out.returncode,out.stdout,out.stderr)))
    print("PASS SDL2 arrows, keypad, Escape and INP(&H60) make/break codes")


def ui_tick(qbc):
    # No keyboard polling or explicit _DISPLAY inside either busy loop.
    Path("keys.bas").write_text('''SCREEN 13
PSET (0,0),15
IF COMMAND$="loop" THEN
  DO
  LOOP
END IF
spin:
GOTO spin
''')
    src = run([qbc, "-EE", "keys.bas"]).decode()
    pos = src.index("B_StmtPSET(", src.index("void QBmain()\n{"))
    pos = src.index("\n", pos)
    build_sdl(src[:pos] + r"""
    static auto main_thread = SDL_ThreadID();
    static unsigned calls = 0;
    B_VideoPump = [](bool force) {
        if(SDL_ThreadID()!=main_thread) std::abort();
        ++calls;
        B_Video.pump(force);
    };
    for(int i=0; i<100000; ++i) B_STATEMENT();
    if(calls>100) std::abort(); // guard against pumping on every iteration
    B_VideoPump = [](bool force) {
        if(SDL_ThreadID()!=main_thread) std::abort();
        B_Video.pump(force);
        if(!CurScreen->dirty && B_Video.frame.at(0)==CurScreen->Palette[15]) {
            std::puts("ready");
            std::exit(0);
        }
    };
""" + src[pos:])
    for arg in ("loop", "goto"):
        p = subprocess.run(["./keys", arg], capture_output=True, timeout=5,
                           env=dict(os.environ, SDL_VIDEODRIVER="dummy"))
        if p.returncode or p.stdout.strip()!=b"ready":
            raise RuntimeError(repr((arg,p.returncode,p.stdout,p.stderr)))
    print("PASS throttled UI, automatic presentation in empty DO and GOTO loops")


def scanlines(qbc):
    # QBnes polls once per row. Control time so this also works on slow CI.
    Path("keys.bas").write_text('SCREEN 13\nk$=INKEY$\nPRINT INP(&H60)\n_DISPLAY\n')
    src = run([qbc, "-EE", "keys.bas"]).decode()
    src = src.replace("int main(", "int unused_main(", 1)
    src = "static unsigned ticks;\n" + src.replace("SDL_GetTicks()", "ticks")
    build_sdl(src + r"""
#include <cassert>
int main(int argc, char** argv) {
    B_LibInit(argc,argv);
    B_StmtSCREEN(13);
    const auto black = B_Video.frame.at(0);
    for(int y=0; y<200; ++y) {
        ticks = y * 12 / 200;
        CurScreen->Hline(y,0,319,15);
        if(y==100) {
            SDL_Event e{};
            e.type=SDL_KEYDOWN;
            e.key.keysym.sym=SDLK_RIGHT;
            assert(SDL_PushEvent(&e)==1);
            assert(CurScreen->Inkeys(false)==std::string("\0M",2));
            assert(B_FuncINP(0x60)==0xe0 && B_FuncINP(0x60)==0x4d);
        } else CurScreen->Inkeys(false);
        assert(CurScreen->dirty && B_Video.frame.at(0)==black);
    }
    ticks=12;
    CurScreen->Inkeys(false);
    assert(!CurScreen->dirty && B_Video.frame.at(0)==CurScreen->Palette[15]);
    CurScreen->Hline(0,0,319,0);
    B_Stmt_DISPLAY();
    assert(!CurScreen->dirty && B_Video.frame.at(0)==black);
    B_LibDone();
}
""")
    run(["./keys"], stdin=subprocess.DEVNULL,
        env=dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy"))
    print("PASS scanline polling, immediate input, timed redraw and explicit _DISPLAY")


def sdl_traps(qbc):
    Path("keys.bas").write_text("""SCREEN 13
KEY 15,CHR$(1)+CHR$(30)
ON KEY(15) GOSUB shifted
ON KEY(31) GOSUB lastkey
KEY(0) ON
DO WHILE hits%<2
LOOP
PRINT hits%;LEN(INKEY$)
FOR i%=1 TO 4
PRINT INP(&H60)
NEXT
END
shifted:
hits%=hits%+1
RETURN
lastkey:
hits%=hits%+1
RETURN
""")
    src = run([qbc, "-EE", "keys.bas"]).decode()
    # sdl2-compat 2.32.76 cannot convert a pushed SDL_TEXTINPUT to SDL3.
    # Queue the actual keystrokes, then supply the text at the poll boundary
    # immediately after the matching keydown, as a real keyboard would.
    poll = "while(SDL_PollEvent(&e))"
    if src.count(poll) != 1:
        raise RuntimeError("could not locate the SDL event loop")
    src = src.replace(poll, r"""
    bool pending_text=false;
    auto poll_key = [&]() {
        if(pending_text) {
            pending_text=false;
            e={};
            e.type=SDL_TEXTINPUT;
            e.text.text[0]='A';
            return true;
        }
        if(!SDL_PollEvent(&e)) return false;
        pending_text=(e.type==SDL_KEYDOWN && e.key.keysym.sym==SDLK_a);
        return true;
    };
    while(poll_key())
""")
    pos = src.index("\n", src.rindex("B_KeyControl("))
    build_sdl(src[:pos] + r"""
for (int key : {SDLK_a,SDLK_F12})
{
    SDL_Event e{};
    e.type=SDL_KEYDOWN;
    e.key.keysym.sym=key;
    e.key.keysym.mod=key==SDLK_a ? KMOD_LSHIFT : 0;
    if(SDL_PushEvent(&e)!=1) std::abort();
    e.type=SDL_KEYUP;
    if(SDL_PushEvent(&e)!=1) std::abort();
}
""" + src[pos:])
    out = subprocess.run(["./keys"], stdin=subprocess.DEVNULL, capture_output=True, timeout=5,
                         env=dict(os.environ,SDL_VIDEODRIVER="dummy",SDL_AUDIODRIVER="dummy"))
    if out.returncode or out.stdout.split()!=b"2 0 30 158 88 216".split():
        raise RuntimeError(repr((out.returncode,out.stdout,out.stderr)))

    print("PASS SDL2 KEY traps consume text and preserve raw port 60h input")


def graphics(qbc, sample):
    # Test the original draw routine and all 900 pixels of each array.
    # Bypass the interactive intro and delays. Keep the actual palette calls.
    src = run([qbc, "-EE", sample]).decode("latin1")
    src = src.replace("int main(", "int unused_main(",1)
    build_sdl(src + r"""
int main(int argc, char **argv){
 B_LibInit(argc,argv);
 int failures=0;
 MODE_i=9; PI_d=acos(-1.0); B_StmtSCREEN(MODE_i); SETSCREEN_f();
 B_StmtVIEW_PRINT(9,24); B_StmtPALETTE(1, BACKCOLOR_i);
 int pixels[3][30][30]{};
 for(int a=1; a<=3; ++a) {
  DRAWGORILLA_f(278,175,a);
  int count=0, other=0;
  for(int y=0;y<350;y++) for(int x=0;x<640;x++){
    int c=CurScreen->GetPixel(x,y);
    if(x>=263 && x<293 && y>=174 && y<204) {pixels[a-1][y-174][x-263]=c; count+=c==1;}
    else other+=c!=0;
  }
  printf("a=%d pixels=%d outside=%d\n",a,count,other);
  if(other || !count) ++failures;
  B_StmtCLS(2);
 }
 B_StmtVIEW_PRINT(1,25); B_StmtPALETTE(1,46);
 for(int a=1; a<=3; ++a) {
  auto& arr = a==1?GORR_l_a:(a==2?GORL_l_a:GORD_l_a);
  B_PutImage(false,265,175,arr,B_Blit::Pset);
  B_Video.pump(true, true);
  int diff=0, colors=0;
  for(int y=0;y<30;y++) for(int x=0;x<30;x++){
   diff+=pixels[a-1][y][x]!=CurScreen->GetPixel(265+x,175+y);
   colors+=B_Video.frame[(175+y)*640+265+x]!=(pixels[a-1][y][x]?0xffaa55:0xaa);
  }
  if(diff || colors || arr.container[0]!=0x1e001e) ++failures;
  printf("a=%d header=%08x index_diff=%d rgb_diff=%d bg=%06x fg=%06x\n",a,arr.container[0],diff,colors,CurScreen->Palette[0],CurScreen->Palette[1]);
 }
 if(GORD_l_a.container==GORL_l_a.container || GORD_l_a.container==GORR_l_a.container ||
    GORL_l_a.container==GORR_l_a.container) ++failures;
 B_StmtPALETTE();
 if(CurScreen->Palette[0] || CurScreen->Palette[1]!=0xaa) ++failures;
 B_StmtSCREEN(13);
 B_StmtPALETTE(2, 63 + 31*256);
 if(CurScreen->Palette[2]!=0xff7d00) ++failures;
 B_LibDone();
 return failures!=0;
}
""")
    out = subprocess.run(["./keys"], stdin=subprocess.DEVNULL, capture_output=True, timeout=10,
                         env=dict(os.environ,SDL_VIDEODRIVER="dummy",SDL_AUDIODRIVER="dummy"))
    if out.returncode or out.stdout.count(b"index_diff=")!=3:
        raise RuntimeError(repr((out.returncode,out.stdout,out.stderr)))
    print("PASS SCREEN 9 sprite bounds, three distinct captures, indices and displayed RGB")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qbc", type=Path, default=Path("./qbc"), nargs="?")
    compiler = parser.parse_args().qbc.resolve()
    sample = Path(__file__).resolve().parents[1] / "testcases" / "gorilla.bas"
    here = Path.cwd()
    with tempfile.TemporaryDirectory() as work:
        os.chdir(work)
        try:
            joypad(compiler, sample.with_name("qbnes.bas"))
            terminal(compiler)
            encoding(compiler)
            sdl(compiler)
            sdl_traps(compiler)
            ui_tick(compiler)
            scanlines(compiler)
            graphics(compiler, sample)
        finally:
            os.chdir(here)
