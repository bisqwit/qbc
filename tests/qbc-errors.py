#!/usr/bin/env python3
"""Exercise fatal runtime error reporting in all three error frameworks."""
import argparse
from pathlib import Path
import os
import subprocess
import tempfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("qbc", type=Path, nargs="?", default=Path("./qbc"))
qbc = parser.parse_args().qbc.resolve()
env = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
with tempfile.TemporaryDirectory() as work:
    work = Path(work)
    env["TMPDIR"] = str(work)
    def run(source, flags, expected, absent=(), output=()):
        (work / "case.bas").write_text(source)
        build = subprocess.run([qbc, *flags, "-O1", "case.bas", "-o", "test"],
                               cwd=work, env=env, capture_output=True, timeout=90)
        if build.returncode:
            raise RuntimeError(build.stderr.decode(errors="replace"))
        p = subprocess.run(["./test"], cwd=work, env=env, capture_output=True, timeout=5)
        if (p.returncode == 0 or any(x not in p.stderr for x in expected)
                or any(x in p.stderr for x in absent)
                or p.stdout.split() != list(output)):
            raise RuntimeError(repr((flags, p.returncode, p.stdout, p.stderr)))
    src = """SCREEN 9
x%=12: y%=20
rad!= -2.5
CIRCLE STEP (x%, y%), rad!, 3, , , -1.57
"""
    details = (b"Illegal function call", b"Runtime error raised in B_CIRCLE",
               b"macro/circle.hh:", b"B_CIRCLE(step=1, x=12, y=20, radius=-2.5, color=3",
               b"start=<omitted>, end=<omitted>, aspect=-1.57")
    for mode in (["-fno-resume"], ["-fresume", "-fno-erl"], ["-fresume", "-ferl"]):
        run(src, mode, details + ((b"case.bas:4:",) if "-ferl" in mode else ()))
        print("PASS", " ".join(mode))
    # No stale diagnostic after a handled error, including when a subsequent
    # statement fails outside the original primitive.
    run("""ON ERROR GOTO caught
SCREEN 9
CIRCLE (12,20),-2
ON ERROR GOTO 0
ERROR 5
END
caught:
PRINT ERR
RESUME NEXT
""", [], (b"Illegal function call",), (b"B_CIRCLE(",), (b"5",))
    print("PASS RESUME NEXT clears the error context")
    # A rethrow of the active error must keep the original argument values.
    for mode in (["-fresume", "-fno-erl"], ["-fresume", "-ferl"]):
        run("""ON ERROR GOTO caught
SCREEN 9
CIRCLE (12,20),-2
END
caught:
ON ERROR GOTO 0
""", mode, (b"B_CIRCLE(step=0, x=12, y=20, radius=-2", b"Runtime error raised in B_CIRCLE")
            + ((b"case.bas:3:",) if "-ferl" in mode else ()))
        print("PASS disabled error handler retains its original context", " ".join(mode))
