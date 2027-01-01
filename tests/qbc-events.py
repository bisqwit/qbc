#!/usr/bin/env python3
"""Exercise generated event handlers in native programs, without a display or speakers."""
import argparse
import os
from pathlib import Path
import pty
import select
import subprocess
import tempfile


def build(name, source):
    src = Path(name + ".bas")
    src.write_text(source)
    result = subprocess.run([compiler, src, "-O1", "-o", name], capture_output=True, timeout=90)
    if result.returncode or b"not implemented" in result.stderr:
        raise RuntimeError(result.stderr.decode(errors="replace"))
    return "./" + name


def check(name, source, expected):
    program = build(name, source)
    output = subprocess.check_output([program], stdin=subprocess.DEVNULL, timeout=9)
    if output.split() != expected.encode().split():
        raise RuntimeError(f"{name}: {output!r}")
    print("PASS", name)


def keyboard():
    program = build("keyboard", """KEY 1,"ok"+CHR$(13)
KEY 15,CHR$(0)+CHR$(30)
ON KEY(1) GOSUB fone
ON KEY(11) GOSUB arrow
ON KEY(15) GOSUB alpha
KEY(0) ON
KEY(15) STOP
PRINT "ready"
DO WHILE hit%=0
LOOP
PRINT "stopped"
KEY(15) ON
PRINT "enabled"
KEY(0) OFF
PRINT "input"
LINE INPUT s$
PRINT "macro=";s$
END
fone:
PRINT "unexpected"
RETURN
arrow:
hit%=1
RETURN
alpha:
PRINT "alpha"
RETURN
""")
    master, slave = pty.openpty()
    try:
        with subprocess.Popen([program], stdin=slave, stdout=subprocess.PIPE, bufsize=0) as p:
            try:
                if not select.select([p.stdout], [], [], 5)[0] or p.stdout.readline()!=b"ready\n":
                    raise RuntimeError("keyboard not ready")
                # STOP remembers a single event. The arrow must interrupt an
                # empty loop. The untrapped F1 expands during LINE INPUT.
                os.write(master, b"aa\x1b[A")
                for word in b"stopped alpha enabled input".split():
                    if not select.select([p.stdout], [], [], 5)[0] or p.stdout.readline().strip()!=word:
                        raise RuntimeError(f"expected {word!r}")
                os.write(master, b"\x1bOP")
                out, _ = p.communicate(timeout=5)
                if p.returncode or out.split() != [b"macro=ok"]:
                    raise RuntimeError(repr(out))
            finally:
                if p.poll() is None:
                    p.kill()
    finally:
        os.close(slave)
        os.close(master)
    print("PASS keyboard")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qbc", type=Path, default=Path("./qbc"), nargs="?")
    compiler = parser.parse_args().qbc.resolve()
    os.environ.update(SDL_AUDIODRIVER="dummy", SDL_VIDEODRIVER="dummy")
    with tempfile.TemporaryDirectory() as work:
        os.chdir(work)
        check("timer-sub", """DECLARE SUB spin ()
DIM SHARED hit%
CALL spin
PRINT "resumed";hit%
END
handler:
hit%=hit%+1
IF hit%=2 THEN TIMER OFF
RETURN
SUB spin
ON TIMER(1) GOSUB handler
TIMER ON
DO WHILE hit%<2
LOOP
END SUB
""", "resumed 2")
        check("timer-transfer", """ON TIMER(1) GOSUB 100
TIMER ON
TIMER STOP
SLEEP 2
PRINT "stopped"
TIMER ON
PRINT "unexpected"
END
100 GOSUB nested
RETURN 200
nested:
PRINT "nested"
RETURN
200 TIMER OFF
PRINT "ok"
END
""", "stopped nested ok")
        # SLEEP must dispatch before NEXT increments the loop counter.
        check("timer-sleep", """ON TIMER(1) GOSUB wake
TIMER ON
FOR i%=1 TO 1
SLEEP 0
NEXT
PRINT "awake";i%
END
wake:
TIMER OFF
PRINT "timer";i%
RETURN
""", "timer 1 awake 2")
        check("timer-reenter", """ON TIMER(1) GOSUB again
TIMER ON
DO WHILE n%<2
LOOP
PRINT "done";n%
END
again:
IF busy% THEN PRINT "recursive": END
busy%=1
n%=n%+1
IF n%=1 THEN SLEEP 2
IF n%=2 THEN TIMER OFF
busy%=0
RETURN
""", "done 2")
        check("timer-run", """GOTO start
100 PRINT "restarted";n%
SLEEP 1
PRINT "ok"
END
start:
n%=123
ON TIMER(1) GOSUB again
TIMER ON
SLEEP 0
PRINT "wrong"
END
again:
RUN 100
""", "restarted 0 ok")
        check("timer-off", """ON TIMER(1) GOSUB again
TIMER ON
TIMER STOP
SLEEP 2
TIMER OFF
TIMER ON
ON TIMER(1) GOSUB 0
SLEEP 2
PRINT "ok"
END
again:
PRINT "wrong"
END
""", "ok")
        check("key-line", """KEY 1,"alpha"
KEY 30,"eleven"
KEY ON
CLS
PRINT SCREEN(25,2)
KEY OFF
PRINT SCREEN(25,2)
KEY LIST
""", "97 32 F1 alpha F2 F3 F4 F5 F6 F7 F8 F9 F10 F11 eleven F12")
        keyboard()
        check("play-threshold", """ON PLAY(2) GOSUB low
PLAY ON
PLAY "MFT255P64P64"
PRINT PLAY(0)
PLAY "MBMLT120P4P4P4P4"
DO WHILE hit%=0
LOOP
PRINT "done"
END
low:
PRINT "low";PLAY(123)
hit%=1
RETURN
""", "0 low 1 done")
