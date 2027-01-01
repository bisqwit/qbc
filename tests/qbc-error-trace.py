#!/usr/bin/env python3
"""Exercise fatal runtime error reporting in all three error frameworks."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os
import resource
import signal
import subprocess
import tempfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("qbc", type=Path, nargs="?", default=Path("./qbc"))
parser.add_argument("-j", type=int, default=1)
opts = parser.parse_args()
if opts.j < 1: parser.error("Use a positive job count")
qbc = opts.qbc.resolve()
resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
def run(source, flags, expected, absent=(), output=()):
    with tempfile.TemporaryDirectory() as work:
        work = Path(work)
        env = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy", TMPDIR=str(work))
        (work / "case.bas").write_text(source)
        build = subprocess.run([qbc, *flags, "-O1", "case.bas", "-o", "test"],
                               cwd=work, env=env, capture_output=True, timeout=90)
        if build.returncode:
            raise SystemExit(f"FAIL compiling {' '.join(flags)}\n{source}\n"
                             + build.stderr.decode(errors="replace"))
        p = subprocess.run(["./test"], cwd=work, env=env, capture_output=True, timeout=5)
        # Each program deliberately raises an unhandled BASIC error. A
        # different signal (e.g. SIGSEGV) must not count as a successful test.
        problems = []
        if p.returncode != -signal.SIGABRT:
            problems.append(f"expected SIGABRT, got return code {p.returncode}")
        problems.extend(f"missing diagnostic {x!r}" for x in expected if x not in p.stderr)
        problems.extend(f"unexpected diagnostic {x!r}" for x in absent if x in p.stderr)
        if p.stdout.split() != list(output):
            problems.append(f"expected stdout tokens {output!r}, got {p.stdout!r}")
        if problems:
            raise SystemExit(f"FAIL {' '.join(flags)}\n{source}\n" + "\n".join(problems)
                             + "\n" + p.stderr.decode(errors="replace"))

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

# The inner failure must annotate its parameters and unwind through
# the outer primitive in every framework; only the full one adds ERL.
for mode in (["-fno-resume"], ["-fresume", "-fno-erl"], ["-fresume", "-ferl"]):
    run("SCREEN 9\nLINE (1,2)-(6,7),99\n", mode,
        (b"Runtime error raised in VerifyColor", b"VerifyColor(c=99)", b"B_StmtLINE(step1=0, x1=1, y1=2"))
    print("PASS nested trace", " ".join(mode))

run("""DECLARE FUNCTION bump% (dummy%)
DIM SHARED calls%
SCREEN 9
ON ERROR GOTO caught
CIRCLE (12,20), bump%(0)
END
caught:
PRINT calls%
ON ERROR GOTO 0
FUNCTION bump%(dummy%)
calls%=calls%+1
bump%=-2
END FUNCTION
""", ["-fresume", "-ferl"], (b"radius=-2", b"case.bas:5:"), output=(b"1",))
print("PASS evaluated arguments are not evaluated again")

cases = [
    ("open", 'OPEN "missing-data" FOR INPUT AS #1\n',
     (b'B_OPEN_Do(filename="missing-data", filenumber=1', b"File not found"), []),
    ("file-get", 'GET #9, 3\n',
     (b"B_StmtGET(filenumber=9, recnumber=3", b"Bad file name or number"), []),
    ("file-put", 'PUT #9, 4\n',
     (b"B_StmtPUT(filenumber=9, recnumber=4", b"Bad file name or number"), []),
    ("line", 'SCREEN 9\nLINE (1,2)-(6,7), 99\n',
     (b"B_StmtLINE(step1=0, x1=1, y1=2", b"color=99", b"VerifyColor(c=99)"), []),
    ("paint", 'SCREEN 9\nPAINT (1,2), 99\n',
     (b"VerifyColor(c=99)", b"B_StmtPAINT(step=0, x=1, y=2, paint=99, border=<omitted>)"), []),
    ("paint-border", 'SCREEN 9\nPAINT (1,2), , 99\n',
     (b"VerifyColor(c=99)", b"B_StmtPAINT(step=0, x=1, y=2, paint=<omitted>, border=99)"), []),
    ("pset", 'SCREEN 9\nPSET (1,2), 99\n',
     (b"B_StmtPSET(step=0, x=1, y=2, color=99)",), []),
    ("preset", 'SCREEN 9\nPRESET (1,2), 99\n',
     (b"B_StmtPRESET(step=0, x=1, y=2, color=99)",), []),
    ("graphics-get", 'SCREEN 9\nDIM pic%(0)\nGET (0,0)-(2,2),pic%\n',
     (b"B_GetImage(", b"configure(capacity=2)"), []),
    ("graphics-put", 'SCREEN 9\nDIM pic%(2)\nPUT (1,2),pic%,PSET\n',
     (b'B_PutImage(step=0, x0=1, y0=2, op=3)', b"dimensions(wbits=0"), []),
    ("draw", 'SCREEN 9\nDRAW "R1Z"\n',
     (b'DoDraw(commands="R1Z")', b"cmd=90, a=3"), []),
    ("play", 'PLAY "T0"\n',
     (b'B_PLAY_Iter(chno=0, pattern="T0")', b"Parse(ParseBuffer="), []),
    ("string", 'PRINT MID$("a"+CHR$(0)+"b"+CHR$(10),0,1)\n',
     (br'B_FuncMID_S(s="a\x00b\x0A", pos=0, count=1',), []),
    ("string-truncated", 'PRINT LEFT$(STRING$(80,65),-1)\n',
     (b'A'*64 + b'"... (80 bytes), count=-1',), []),
    ("using", 'PRINT USING "##"; "x"\n',
     (b'Do1param(v="x", pos=', b"Type mismatch"), []),
    ("static-bound", 'DIM a%(1 TO 3)\ni%=4\nPRINT a%(i%)\n',
     (b"B_StaticBoundCheck(value=4, begin=1, size=3)",), ["-fcheck-subscripts"]),
    ("dynamic-bound", "'$DYNAMIC\nDIM a%(1 TO 3)\ni%=0\nPRINT a%(i%)\n",
     (b"Index(index=0, which_index=0, begin[which_index]=1, length[which_index]=3)",), []),
    ("wrapped-static-bound", "DECLARE SUB check(a%())\nDIM a%(1 TO 2,1 TO 2)\nREDIM b%(1 TO 2,1 TO 2)\nCALL check(a%())\nCALL check(b%())\nEND\nSUB check(a%())\nPRINT a%(9,1)\nEND SUB\n",
     (b"macro/magicarray_static.hh:", b"Index(which_index=2, numdims=2, start=8, totalsize=4)"), []),
    ("wrapped-dynamic-bound", "DECLARE SUB check(a%())\nDIM a%(1 TO 2,1 TO 2)\nREDIM b%(1 TO 2,1 TO 2)\nCALL check(b%())\nCALL check(a%())\nEND\nSUB check(a%())\nPRINT a%(9,1)\nEND SUB\n",
     (b"macro/magicarray_dynamic.hh:", b"Index(start=8)"), []),
]
def check(case):
    name, source, expected, flags = case
    run(source, ["-fresume", "-ferl", *flags], expected)
    return name

with ThreadPoolExecutor(max_workers=opts.j) as pool:
    for name in pool.map(check, cases):
        print("PASS", name)
