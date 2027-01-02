#!/usr/bin/env python3
"""Compile the supplied BASIC programs with unfiltered GCC warnings.

Run from the source root with python3 tests/qbc-warnings.py ./qbc -j4.
Keep warnings about BASIC source visible. Fail on runtime warnings, pedantic
diagnostics, unexpected translation failures and C++ compilation errors.
"""
import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import shlex
import shutil
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qbc", type=Path, default=Path("./qbc"), nargs="?")
    parser.add_argument("-j", type=int, default=1)
    args = parser.parse_args()
    qbc = args.qbc.resolve()
    cases = sorted(Path("testcases").glob("*.bas"))
    if not cases or args.j < 1:
        parser.error("run from the source root with a positive job count")

    env = dict(os.environ, LC_ALL="C", CPPFLAGS="", CXXFLAGS="")
    sdl = ["sdl2-config", "--cflags"] if shutil.which("sdl2-config") else ["pkg-config", "--cflags", "sdl2"]
    flags = shlex.split(subprocess.check_output(sdl, text=True))
    gcc = ["g++", "-std=c++26", "-Wall", "-Wextra", "-pedantic", "-pthread",
           "-fdiagnostics-color=never", *flags, "-x", "c++", "-c", "-", "-o", os.devnull]
    # These inputs currently exercise QBC diagnostics before GCC can run.
    rejected = {"arrtest.bas": b"REDIM of a parameter array is not supported",
                "open_statements_test.bas": b"Expected: ',' or FOR; got end of line"}

    def check(path):
        # -EE bypasses the driver's -Wno-* options. Compile but never run the sample.
        src = subprocess.run([qbc, "-EE", path], capture_output=True, env=env)
        if src.returncode:
            if src.returncode == 255 and path.name in rejected and rejected[path.name] in src.stderr:
                return "REJECT", [], rejected[path.name].decode()
            return "FAIL", [], src.stderr.decode(errors="replace")
        build = subprocess.run(gcc, input=src.stdout, capture_output=True, env=env)
        log = build.stderr.decode(errors="replace")
        warnings = [line for line in log.splitlines() if ": warning:" in line]
        if build.returncode or any(not w.startswith(f"{path}:") or "[-Wpedantic]" in w
                                   for w in warnings):
            return "FAIL", warnings, log
        return "PASS", warnings, "\n".join(warnings)

    counts = Counter()
    total = 0
    with ThreadPoolExecutor(max_workers=args.j) as pool:
        for path, (status, warnings, detail) in zip(cases, pool.map(check, cases)):
            counts[status] += 1
            total += len(warnings)
            print(f"{status:6} {path}  {len(warnings)} GCC warnings")
            if detail:
                print(detail.rstrip())
    print(f"{counts['PASS']} passed, {counts['REJECT']} expected QBC rejections, "
          f"{counts['FAIL']} failed, {total} GCC warnings")
    return int(bool(counts["FAIL"]))


if __name__ == "__main__":
    raise SystemExit(main())
