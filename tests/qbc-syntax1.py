#!/usr/bin/env python3
"""Independent, bounded syntax checks. Run with python3 tests/qbc-syntax.py ./qbc.

The OPEN domain models the forms in open_statements_test.bas. An extension
goes in the spec only after checking an independent reference. Never run the
generated OPEN batch or interactive sample programs.
"""
import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
import os
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SAMPLES = ROOT / "testcases"
OPEN = {
    "mode": ("INPUT", "OUTPUT", "APPEND", "BINARY", "RANDOM"),
    "access": ("", "ACCESS READ", "ACCESS WRITE", "ACCESS READ WRITE"),
    "sharing": ("", "SHARED", "LOCK READ", "LOCK WRITE", "LOCK READ WRITE"),
    "number": ("57", "#57"),
    "length": ("", " LEN=4"),
}
OLD = {"mode": ('"O"', '"i"', '"r"', '"B"', '"A"', '"K"', 's$'),
       "length": ("", ",4")}


def expand(template, spec):
    for values in product(*spec.values()):
        yield " ".join(template.format(**dict(zip(spec, values))).split())


def open_cases():
    generated = list(expand('OPEN "test.txt" FOR {mode} {access} {sharing} AS {number}{length}', OPEN))
    generated.extend(expand('OPEN {mode},57,"test.txt"{length}', OLD))
    source = (SAMPLES / "open_statements_test.bas").read_text(encoding="ascii")
    before, marker, after = source.partition("REM INVALID OPEN statements:")
    if not marker:
        raise ValueError("OPEN fixture lost its boundary marker")
    valid = [" ".join(s.split()) for s in before.splitlines() if s.startswith("OPEN ")]
    missing, extra = Counter(valid) - Counter(generated), Counter(generated) - Counter(valid)
    if missing or extra:
        raise ValueError(f"spec disagrees with OPEN fixture: missing {missing}, extra {extra}")
    # Combine valid cases for a single C++ build. Diagnostics preserve the line index.
    yield f"OPEN ({len(generated)} valid)", ("\n".join(generated) + "\n").encode(), "build"
    bad = [s for s in after.splitlines() if s.startswith("OPEN ")]
    if not bad:
        raise ValueError("no active invalid OPEN examples")
    for line in bad:
        yield f"reject {line}", (line + "\n").encode(), "reject"


def cases(args):
    yield from open_cases()
    for name in ("stringcompare", "minimato", "gorilla", "nibbles", "sfield_qb64",
                 "bit_test", "kumma"):
        yield name, (SAMPLES / (name + ".bas")).read_bytes(), "build"
    if args.declarations:
        files = sorted((ROOT / "testsuite/declarations").glob("*.test"))
        if not files:
            raise ValueError("no declaration fixtures")
        for path in files:
            yield path.name, path.read_bytes(), args.declarations


def check(qbc, item):
    name, src, stage = item
    with tempfile.TemporaryDirectory(prefix="qbc-spec-") as tmp:
        path = Path(tmp)
        (path / "case.bas").write_bytes(src)
        cmd = [qbc, "case.bas"] + (["-o", "program"] if stage == "build" else ["-EE"])
        try:
            proc = subprocess.run(cmd, cwd=tmp, timeout=90, env=dict(os.environ, TMPDIR=tmp),
                                  capture_output=True)
        except (OSError, subprocess.TimeoutExpired) as e:
            return f"{name}: {e}"
        rc = proc.returncode
        if stage == "reject":
            # Signal death, internal crashes and backend failures are not syntax diagnostics.
            if rc == 255 and re.search(rb"^case\.bas:\d+:\d+: Error:", proc.stderr, re.M):
                return
        elif rc == 0:
            if stage == "build" and os.access(path / "program", os.X_OK):
                return
            if stage == "emit" and proc.stdout.strip():
                return
        lines = proc.stderr.decode(errors="replace").splitlines()
        reason = next((s for s in lines if "error:" in s.lower()), (lines or [""])[-1])
        return f"{name} ({stage}, exit {rc}): {reason[:240]}"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qbc", type=Path, nargs="?", default=Path("./qbc"))
    parser.add_argument("-j", type=int, default=2)
    parser.add_argument("--declarations", choices=("emit", "build"),
                        help="also check every declaration fixture individually")
    args = parser.parse_args()
    qbc = args.qbc.resolve()
    if args.j < 1 or not qbc.is_file() or not os.access(qbc, os.X_OK):
        parser.error("supply an executable compiler and a positive job count")
    items = list(cases(args))
    failed = 0
    with ThreadPoolExecutor(args.j) as pool:
        for item, result in zip(items, pool.map(lambda i: check(qbc, i), items)):
            if result:
                failed += 1
                print("FAIL", result, flush=True)
            elif not item[0].endswith(".test"):
                print("PASS", item[0], flush=True)
    print(f"{len(items)-failed}/{len(items)} checks passed")
    return int(bool(failed))


if __name__ == "__main__":
    raise SystemExit(main())
