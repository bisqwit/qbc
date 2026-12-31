#!/usr/bin/env python3
"""Compare PRINT against testcases/print-testcases.txt.gz and exercise WRITE and WRITE #.

Run from the checkout with python3 tests/qbc-output.py ./qbc -j4 --results output.jsonl
Each case starts at column one. An extra PRINT of a reserved marker frames the
bytes and resets the column, including after a trailing comma or semicolon.
The independent model covers the atoms in this corpus only. No QBasic install
is needed. The default score uses the recovered DOS records for the known
fixture. --raw scores the original file. Both scores are always reported.
"""
import argparse
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, replace
import gzip
import hashlib
from itertools import product
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

CORPUS = Path(__file__).resolve().parents[1] / "testcases" / "print-testcases.txt.gz"
if not CORPUS.is_file():
    CORPUS = Path("testcases/print-testcases.txt.gz")
MARK = "~QBC_END~"
# Values written without a sign slot or trailing padding. SINGLE and DOUBLE
# are deliberately distinct. The reference does not use qbc's formatter.
NUM = {"1!":"1", "-1.":"-1", "-1.3!":"-1.3", "-999999999!":"-1E+09",
       "32767":"32767", "-32768":"-32768", "5%":"5", "-9999999!":"-9999999",
       "3.41516161161616#":"3.41516161161616", "3.41516161161616":"3.41516161161616"}
STR = {'"cat"':"cat", '""':"", '"a,b"':"a,b", '" x "':" x "}
for key in ("1!", "5%", "-9999999!", "32767", "-32768", "3.41516161161616#",
            "3.41516161161616"):
    STR[f"STR$({key})"] = ("" if NUM[key].startswith("-") else " ") + NUM[key]


@dataclass(frozen=True)
class Case:
    suite: str
    line: int
    source: str
    expected: str
    model: str
    raw: str


def print_model(body):
    out = ""
    for atom in re.split("([,;])", body):
        if atom in ("", ";"):
            continue
        if atom == ",":
            col = len(out.rsplit("\n", 1)[-1])
            gap = 14 - col % 14
            out += "\n" if col + gap + 14 > 80 else " " * gap
        elif atom in NUM:
            value = NUM[atom]
            out += ("" if value.startswith("-") else " ") + value + " "
        else:
            out += STR[atom]
    return out if body.endswith((",", ";")) else out + "\n"


# Restrict repairs to the original corpus, even if a different gzip encoder
# was used. Never consult compiler output or the formatting model here.
ORIGINAL = "403707d30255590e87cdda2e1dc66be9e5b65494db231227be5a8d786e8bfa78"


def restore(block):
    # The converter replaced LF X with <newline>. An empty PRINT ; record
    # begins immediately with its marker X, so it swallowed the preceding
    # record delimiter. readline() then supplied empty strings at block end.
    values = [c.raw for c in block]
    for i, case in enumerate(block):
        if not i or not re.fullmatch("PRINT ;+", case.source):
            continue
        j = i-1
        while j and not values[j]:
            j -= 1
        if not values[j].endswith("\n") or values[-1] != "":
            raise ValueError(f"unexpected DOS framing at row {case.line}")
        values[j] = values[j][:-1]
        values.pop()
        values.insert(i, "")
    return [replace(c, expected=v) for c,v in zip(block,values)]


def prints(path):
    with gzip.open(path, "rb") as f:
        data = f.read()
    original = hashlib.sha256(data).hexdigest() == ORIGINAL
    block = []
    for i, line in enumerate(data.decode("ascii").splitlines(), 1):
        src, sep, expected = line.rpartition(" ' prints ")
        if not (sep and src.startswith("PRINT ") and expected.startswith('"')
                and expected.endswith('"') and MARK not in line):
            raise ValueError(f"{path}:{i}: unrecognized fixture")
        raw = expected[1:-1].replace("<newline>", "\n")
        block.append(Case("print", i, src, raw, print_model(src[6:].strip()), raw))
        if len(block) == 500:
            yield from restore(block) if original else block
            block = []
    yield from restore(block) if original else block


def writes(to_file):
    suite = "write-file" if to_file else "write"
    prefix = "WRITE #1, " if to_file else "WRITE "
    atoms = tuple(NUM) + tuple(STR)
    n = 0
    # All one- and two-field combinations, plus three-field permutations
    # on a smaller domain, including empty strings and embedded commas.
    for count in range(4):
        fields = atoms if count < 3 else ("1!", "-1.3!", "3.41516161161616#",
                                          '""', '"a,b"', "STR$(5%)", '" x "')
        for row in product(fields, repeat=count):
            n += 1
            text = ",".join(NUM[k] if k in NUM else '"' + STR[k] + '"' for k in row) + "\n"
            yield Case(suite, n, (prefix + ",".join(row)).rstrip(), text, text, text)


def write_groups(to_file):
    rows = list(writes(to_file))
    for start in range(0, len(rows), 500):
        name = ("WF" if to_file else "WC") + str(start // 500)
        yield name, rows[start:start+500]


def export_write(directory):
    # All fields are printable ASCII without CR/LF. One line per WRITE,
    # including a blank line for an empty list. No delimiter substitution.
    directory.mkdir(parents=True, exist_ok=False)
    commands = ["@ECHO OFF"]
    for file in (False, True):
        for name, group in write_groups(file):
            lines = [case.source for case in group]
            command = "QBASIC /RUN " + name + ".BAS"
            if file:
                lines = [f'OPEN "{name}.TXT" FOR OUTPUT AS #1'] + lines + ["CLOSE #1"]
            else:
                command += " > " + name + ".TXT"
            commands.append(command)
            lines.append("SYSTEM")
            (directory / (name + ".BAS")).write_bytes(("\r\n".join(lines)+"\r\n").encode("ascii"))
    (directory / "RUN.BAT").write_bytes(("\r\n".join(commands)+"\r\n").encode("ascii"))


def write_reference(file, directory):
    if directory is None:
        yield from writes(file)
        return
    files = {f.name.upper(): f for f in directory.iterdir()}
    for name, group in write_groups(file):
        path = files.get(name+".TXT")
        if not path:
            raise ValueError(f"{directory}: missing {name}.TXT")
        rows = path.read_bytes().replace(b"\r\n",b"\n").split(b"\n")
        if len(rows) != len(group)+1 or rows[-1]:
            raise ValueError(f"{path}: expected {len(group)} newline-terminated records")
        for case, row in zip(group, rows):
            value = row.decode("latin1")+"\n"
            yield replace(case,raw=value,expected=value)


def batch(qbc, cases):
    file = cases[0].suite == "write-file"
    marker = ('PRINT #1, ' if file else 'PRINT ') + '"' + MARK + '"\n'
    program = "".join(c.source + "\n" + marker for c in cases)
    if file:
        program = 'OPEN "out" FOR OUTPUT AS #1\n' + program + 'CLOSE #1\n'
    with tempfile.TemporaryDirectory(prefix="qbc-output-") as tmp:
        root = Path(tmp)
        (root / "case.bas").write_text(program, encoding="ascii")
        env = dict(os.environ, TMPDIR=tmp)
        for stage, cmd, timeout in (("build", [qbc,"case.bas","-o","prog"],120),
                                    ("run", ["./prog"],15)):
            try:
                p = subprocess.run(cmd, cwd=tmp, env=env, stdin=subprocess.DEVNULL,
                                   capture_output=True, timeout=timeout)
            except (subprocess.TimeoutExpired, OSError) as exc:
                return None, f"{stage}: {exc}"
            if p.returncode:
                lines = p.stderr.decode(errors="replace").splitlines()
                msg = next((s for s in lines if "error:" in s.lower()), (lines or [""])[0])
                return None, f"{stage} {p.returncode}: {msg[:280]}"
        if file and not (root / "out").exists():
            return None, "missing output file"
        raw = (root / "out").read_bytes() if file else p.stdout
        parts = raw.replace(b"\r\n", b"\n").split((MARK + "\n").encode())
        if len(parts) != len(cases)+1 or parts[-1]:
            return None, f"framing error: {len(parts)-1} records for {len(cases)} statements"
        return [s.decode("latin1") for s in parts[:-1]], None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qbc", type=Path, nargs="?", default=Path("./qbc"))
    parser.add_argument("--corpus", type=Path, default=CORPUS)
    parser.add_argument("--suite", choices=["all","print","write","write-file"], default="all")
    parser.add_argument("-j", type=int, default=2)
    parser.add_argument("--batch", type=int, default=1000)
    parser.add_argument("--limit", type=int, help="first N rows of each suite")
    parser.add_argument("--results", type=Path, help="all individual comparisons, JSON Lines")
    parser.add_argument("--export-write", type=Path, metavar="NEW_DIR",
                        help="create DOS WRITE programs and RUN.BAT, then exit")
    parser.add_argument("--dos-write", type=Path, metavar="DIR",
                        help="score WRITE using RUN.BAT captures in DIR instead of the model")
    parser.add_argument("--save-print", type=Path, metavar="NEW_GZ",
                        help="save recovered PRINT data as a new gzip file, then exit")
    scoring = parser.add_mutually_exclusive_group()
    scoring.add_argument("--raw", action="store_true", help="score original archive bytes")
    scoring.add_argument("--model", action="store_true", help="use model for exit status, still report raw scores")
    a = parser.parse_args()
    if a.export_write:
        export_write(a.export_write)
    if a.save_print:
        with gzip.open(a.save_print, "xt", encoding="ascii", newline="") as out:
            for c in prints(a.corpus):
                escaped = c.expected.replace("\n", "<newline>")
                print(c.source + " ' prints " + '"' + escaped + '"', file=out)
    if a.export_write or a.save_print:
        return 0
    qbc = a.qbc.resolve()
    if not qbc.is_file() or min(a.j,a.batch,a.limit or 1) < 1 or a.limit == 0:
        parser.error("supply a compiler and positive limits")
    score = "raw" if a.raw else "model" if a.model else "expected"
    failed = False
    result = a.results.open("w",encoding="utf-8") if a.results else None
    with ThreadPoolExecutor(a.j) as pool:
        for suite, data in [("print",prints(a.corpus)),
                            ("write",write_reference(False,a.dos_write)),
                            ("write-file",write_reference(True,a.dos_write))]:
            if a.suite not in ("all",suite):
                continue
            if suite != "print":
                print(f"{suite} reference: {a.dos_write or 'generated model'}")
            cases = list(data)[:a.limit]
            if not cases:
                raise ValueError("empty suite")
            groups = [cases[i:i+a.batch] for i in range(0,len(cases),a.batch)]
            # Keep the optional empty-list grammar independent from value lists.
            if suite != "print" and len(groups[0]) > 1:
                groups.insert(0,[groups[0].pop(0)])
            stats = Counter()
            variants = defaultdict(set)
            for group, (actual, error) in zip(groups, pool.map(lambda g: batch(qbc,g),groups)):
                if error:
                    print(f"{suite} {group[0].line}..{group[-1].line}: {error}", flush=True)
                for i,c in enumerate(group):
                    got = actual[i] if actual is not None else None
                    variants[c.source].add(c.raw)
                    stats["raw"] += got == c.raw
                    stats["unscored"] += got is None
                    stats["expected"] += got == c.expected
                    stats["model"] += got == c.model
                    stats["reference_diff"] += c.expected != c.model
                    if got != getattr(c,score) and stats["shown"] < 3:
                        print(f"{suite}:{c.line} {c.source} expected {getattr(c,score)!r} got {got!r}")
                        stats["shown"] += 1
                    if result:
                        print(json.dumps(dict(**vars(c),actual=got,error=error)),file=result)
            if result:
                result.flush()
            print(f"{suite}: {len(cases)} rows, {stats['raw']} raw, {stats['expected']} expected, {stats['model']} model,"
                  f" {stats['unscored']} unscored, {stats['reference_diff']} expected/model differences,"
                  f" {sum(len(v)>1 for v in variants.values())} raw conflicting sources", flush=True)
            failed |= stats[score] != len(cases)
    if result:
        result.close()
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
