#!/usr/bin/env python3
"""Headless QBnes benchmark. Usage: python3 tests/qbc-qbnes.py ./qbc --frames 60

Use --qb for the 320x240 Mode X version. Use the same frame count, compiler and SDL drivers when comparing builds.
The check is on frame contents and completion, not a machine-specific time.
"""
import argparse
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import tempfile


def cartridge():
    # Mapper 0, one PRG bank, one blank CHR bank. Enable rendering and
    # loop at $8005. All three interrupt vectors point to the reset code.
    prg = bytearray(16384)
    prg[:8] = bytes.fromhex("a9 1e 8d 01 20 4c 05 80")
    prg[-6:] = bytes.fromhex("00 80") * 3
    return b"NES\x1a" + bytes([1, 1]) + bytes(10) + prg + bytes(8192)


# Measure at frame boundaries, excluding ROM loading, SDL setup, the
# first two frames, process teardown and the final framebuffer checksum.
PROBE = r"""
{
    using Clock = std::chrono::steady_clock;
    static auto start = Clock::now();
    if(PPU_u.FRAMECOUNT_U == 2) { start = Clock::now(); bench_updates = 0; }
    if(PPU_u.FRAMECOUNT_U == 2 + bench_frames) {
        double ms = std::chrono::duration<double,std::milli>(Clock::now()-start).count();
        unsigned sum = 0;
        for(auto pixel : CurScreen->pages[CurScreen->visible_page].GraphicsBuffer)
            sum = 31*sum + pixel;
        std::printf("\n%d frames, %.3f ms/frame, %.2f fps, %.2f updates/frame, checksum %08x\n",
                    bench_frames, ms/bench_frames, 1000*bench_frames/ms,
                    double(bench_updates)/bench_frames, sum);
        std::exit(sum ? 0 : 1);
    }
}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qbc", type=Path, nargs="?", default=Path("./qbc"))
    parser.add_argument("--frames", type=int, default=10)
    parser.add_argument("--qb", action="store_true", help="benchmark qbnes-qb.bas (Mode X)")
    args = parser.parse_args()
    if not 1 <= args.frames <= 100000:
        parser.error("use 1 to 100000 frames")
    sample = Path(__file__).resolve().parents[1] / "testcases" / ("qbnes-qb.bas" if args.qb else "qbnes.bas")
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        env = dict(os.environ, TMPDIR=tmp, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
        (work / "loop.nes").write_bytes(cartridge())
        src = subprocess.check_output([args.qbc.resolve(), "-EE", sample], cwd=work, env=env)
        counter = b"PPU_u.FRAMECOUNT_l" if args.qb else b"PPU_u.FRAMECOUNT_U"
        marker = counter + b" += BAS_UBYTE(1u);"
        if src.count(marker) != 1:
            raise RuntimeError("could not identify the QBnes frame increment")
        src = src.replace(marker, marker + PROBE.encode("ascii").replace(b"PPU_u.FRAMECOUNT_U", counter))
        update = b"SDL_UpdateWindowSurface(window)"
        if src.count(update) != 1:
            raise RuntimeError("could not identify the SDL update call")
        src = src.replace(update, b"(++bench_updates, " + update + b")")
        src = b"static unsigned bench_updates;\n" + src
        (work / "bench.cc").write_bytes(b"#include <chrono>\n" + src)
        flags = ["-lSDL2"]
        if shutil.which("sdl2-config"):
            flags = shlex.split(subprocess.check_output(["sdl2-config", "--cflags", "--libs"], text=True))
        elif shutil.which("pkg-config") and not subprocess.call(["pkg-config", "--exists", "sdl2"]):
            flags = shlex.split(subprocess.check_output(["pkg-config", "--cflags", "--libs", "sdl2"], text=True))
        cmd = shlex.split(os.environ.get("CXX", "c++")) + ["-std=c++26", "-O3"]
        cmd += shlex.split(os.environ.get("CXXFLAGS", ""))
        subprocess.run(cmd + [f"-Dbench_frames={args.frames}", "bench.cc", "-o", "bench"] + flags,
                       cwd=work, env=env, check=True)
        subprocess.run(["./bench", "loop.nes"], cwd=work, env=env, stdin=subprocess.DEVNULL,
                       check=True, timeout=30 + 5*args.frames)


if __name__ == "__main__":
    main()
