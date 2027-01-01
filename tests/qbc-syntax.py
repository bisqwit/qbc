#!/usr/bin/env python3
"""Generate and compile tests from qbc's language/*.hh syntax definitions.

Run from the qbc source root:
    python3 tests/qbc-syntax.py ./qbc                 # translate to C++
    python3 tests/qbc-syntax.py ./qbc --native        # also compile C++
    python3 tests/qbc-syntax.py ./qbc --filter circle --list

Every declarative syntax definition is expanded: the full form, each optional
part omitted separately, repeated lists, and the shortest form. A small set of
hand-written blocks covers control flow parsed directly by parser.cc. Newly
added definitions are picked up automatically; unknown pattern syntax fails the
run. The language files describe qbc's own syntax, not an independent
specification of QuickBASIC. Generated programs are compiled but never run.
By default, native checks combine tests from the same language file into batches
and split batches that fail. Use --separate to compile each program independently, since some errors
or missing includes depend on the surrounding statements.
"""
import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import signal
import subprocess
import tempfile


class PatternError(ValueError):
    pass


TOKEN = re.compile(
    r'''(?P<ws>\s+)
      | (?P<genstr>\+"(?:\\.|[^"\\])*")
      | (?P<gennum>\+(?:0[xX][0-9a-fA-F]+|-?[0-9]+))
      | (?P<opt>\[<[^>]+>\])
      | (?P<compact><<)
      | (?P<tok><[^>]+>)
      | (?P<id>'[^']*')
      | (?P<str>"(?:\\.|[^"\\])*")
      | (?P<num>[0-9]+)
      | (?P<print>W[PFU])
      | (?P<simple>[NnmosSPVEFALR?%!#()=,\-;])
    ''', re.X)


def unescape(s):
    return re.sub(r'\\(.)', r'\1', s)


def parse_pattern(pattern):
    out = []
    pos = 0
    while pos < len(pattern):
        m = TOKEN.match(pattern, pos)
        if not m:
            raise PatternError(f"unknown syntax at {pattern[pos:]!r}")
        pos = m.end()
        k = m.lastgroup
        if k in ("ws", "genstr", "gennum", "compact") or (k == "simple" and m.group() == "!"):
            continue
        out.append((k, m.group()))
    return out


def expand(token, kind, pattern):
    p = parse_pattern(pattern)

    def walk(overrides, minimal=False):
        decisions = {}

        def choose(key, options):
            if key not in decisions:
                decisions[key] = options
            default = len(options) - 1 if minimal else 0
            idx = overrides.get(key, default)
            return options[min(idx, len(options) - 1)]

        out = []

        def render_range(start, end, rep):
            j = start
            while j < end:
                k, v = p[j]
                key = f"{j}:{rep}"
                if k == "simple":
                    if v == "?":
                        close = j + 1
                        while close < end and p[close] != ("simple", ")"):
                            close += 1
                        if close > j + 1:
                            choice = choose(key, ["keep", "skip"])
                            if choice == "skip":
                                j = close
                                continue
                        j += 1
                        continue
                    if v == "%":
                        # The list continues to the closing parenthesis or end.
                        stop = j + 1
                        depth = 0
                        while stop < end:
                            if p[stop] == ("simple", "("):
                                depth += 1
                            elif p[stop] == ("simple", ")"):
                                if depth == 0:
                                    break
                                depth -= 1
                            stop += 1
                        prev_optional = j > 0 and p[j - 1] == ("simple", "?")
                        options = [1, 2] if not prev_optional else [1, 2, 0]
                        if minimal:
                            options = [1, 2, 0] if prev_optional else [2, 1]
                        count = choose(key, options)
                        for r in range(count):
                            if r:
                                out.append(",")
                            render_range(j + 1, stop, rep + 1 + r)
                        # An optional list whole-skip may also have skipped the
                        # closing paren, which remains below.
                        j = stop
                        continue
                    if v in "#()=,-;":
                        out.append(v)
                        j += 1
                        continue
                    value = None
                    if v == "N":
                        value = "1"
                    elif v in ("n", "m", "o"):
                        # A trailing optional argument may be left out, but the comma
                        # before it stays: WAIT N,N,n allows "WAIT 1, 1,", not "WAIT 1, 1".
                        if j + 1 == end and out and out[-1] == ",":
                            value = choose(key, ["1", None])
                        else:
                            value = choose(key, ["1", ""])
                    elif v == "S":
                        value = '"abc"'
                    elif v == "s":
                        value = choose(key, ['"abc"', ""])
                    elif v == "P":
                        value = '"prompt"'
                    elif v == "V":
                        if token in ("FIELD", "LSET", "RSET") or (token == "ASC" and kind == "STATEMENT") or (
                            token == "LINE" and "INPUT" in out
                        ) or (token == "MID$" and kind == "STATEMENT"):
                            options = ["synS$", "synT$"]
                            value = options[1 if rep == 2 or "synS$" in out else 0]
                        else:
                            values = ["synM%" if "synN%" in out else "synN%",
                                      "synS$", "synArr%(0)"]
                            value = values[0] if minimal else choose(key, values)
                    elif v == "E":
                        value = choose(key, ["synN%", "synS$"])
                    elif v == "F":
                        value = choose(key, ["#1", "1"])
                    elif v == "A":
                        value = "synArr%"
                    elif v in ("L", "R"):
                        value = "synLabel"
                    else:
                        raise PatternError(v)
                    if value:
                        out.append(value)
                    elif value is None:
                        out.append(None)
                elif k == "opt":
                    value = choose(key, [v[2:-2], ""])
                    if value:
                        out.append(value)
                elif k == "tok":
                    out.append(v[1:-1])
                elif k == "id":
                    out.append(v[1:-1])
                elif k == "str":
                    out.append('"' + unescape(v[1:-1]) + '"')
                elif k == "num":
                    out.append(v)
                elif k == "print":
                    if v == "WU":
                        out.extend(choose(key, [(";", "2"), (";", "synN%"), ()]))
                    else:
                        out.extend(choose(key, [
                            ("2", ";", '"abc"'),
                            (),
                            ("synN%", ",", "synS$"),
                            (";",),
                        ]))
                j += 1

        render_range(0, len(p), 0)

        # Context-specific values that are valid for the statement.
        omitted_trailing_optional = bool(out) and out[-1] is None
        body = [x for x in out if x is not None]
        # Omit trailing separators left by omitted optional arguments.
        # A comma that the pattern itself ends with (WRITE #N,) is required.
        pattern_ends_with_comma = bool(p) and p[-1] == ("simple", ",")
        if not omitted_trailing_optional and not pattern_ends_with_comma and not (len(body) >= 2 and body[-1] == "," and token in ("PRINT", "WRITE")
                and body[0] == "#" and "USING" not in body):
            while body and body[-1] == ",":
                body.pop()
        if body and all(x == "," for x in body):
            body = []
        if token == "OPEN":
            if len(body) >= 4 and body[1] == ",":
                # Old-style OPEN mode, filenumber, filename
                body[4] = '"syntax-file.txt"'
                if body[0] == '"abc"' or body[0] == "synS$":
                    body[0] = '"I"'
            else:
                body[0] = '"syntax-file.txt"'
        if token == "VIEW" and body[:1] == ["PRINT"] and len(body) == 4:
            body = ["PRINT", "1", "TO", "10"]
        if token == "DRAW":
            body = ['"R2"']
        if token in ("TIME$", "DATE$") and kind == "STATEMENT":
            body = ["=", '"12:00:00"' if token == "TIME$" else '"01-01-2020"']
        if token in ("PRINT", "LPRINT") and body and "USING" in body:
            u = body.index("USING")
            if u + 1 < len(body):
                body[u + 1] = '"##"'
        if token in ("PAINT",):
            body = ['"A"' if x == '"abc"' else x for x in body]

        def join(parts):
            text = ""
            for part in parts:
                if not text:
                    text = part
                elif part in (",", ")", ";", "=") or text[-1] in ("(", "#", "=", "-"):
                    text += part
                else:
                    text += " " + part
            return text

        body = [x for idx, x in enumerate(body)
                if not (x == "," and idx + 1 < len(body) and body[idx + 1] == ")")]
        args = join(body)
        if kind == "STATEMENT":
            if not args:
                return token, decisions
            if args[0] in ("=",):
                return token + args, decisions
            return token + " " + args, decisions
        expr = token + args
        return "synResult = " + expr if kind == "NUM_FUNCTION" else "synResult$ = " + expr, decisions

    base, decisions = walk({})
    results = [base]

    # Each optional element is varied independently, which keeps the number of
    # tests linear in the size of a definition.
    pending = list(decisions.items())
    for key, options in pending:
        for idx in range(1, len(options)):
            text, more = walk({key: idx})
            results.append(text)

    minimal, _ = walk({}, minimal=True)
    results.append(minimal)

    # Also use variables wherever expressions are accepted.
    def use_vars(text):
        if token in ("OPEN",) and text.startswith("OPEN"):
            return text
        # Replace unquoted tokens only.
        pieces = re.split(r'("[^"]*")', text)
        for n in range(0, len(pieces), 2):
            if n == 0:
                # Preserve the leading keyword.
                prefix = token if kind == "STATEMENT" else (
                    ("synResult = " if kind == "NUM_FUNCTION" else "synResult$ = ") + token)
                rest = pieces[n][len(prefix):]
                rest = substitute(rest)
                pieces[n] = prefix + rest
            else:
                pieces[n] = substitute(pieces[n])
        for n in range(1, len(pieces), 2):
            if pieces[n] == '"abc"':
                pieces[n] = "synS$"
        return "".join(pieces)

    # Match literals exactly: only numeric literals that came from expressions
    # are changed. Definitions containing literal numbers skip this variant.
    def substitute(s):
        return re.sub(r"(?<![\w.%$])([12])(?![\w.])", lambda m: "synN%" if m.group(1) == "1" else "synM%", s)

    if not any(k == "num" for k, _ in p):
        results.append(use_vars(base))

    if token == "SWAP" and kind == "STATEMENT":
        results = [r for r in results if r not in
                   ("SWAP synS$, synN%", "SWAP synN%, synS$")]
        results.extend(["SWAP synS$, synT$", "SWAP synArr%(0), synArr%(1)"])

    # Omitting an optional final argument can leave a trailing comma.
    # Drop those incomplete forms, except empty file PRINT and WRITE lists.
    def complete(text):
        if re.fullmatch(r"(?:PRINT|WRITE) #[^,]+,", text):
            return True
        if re.fullmatch(r"WRITE #.+,", text):
            return True
        if re.fullmatch(r"WAIT .+,", text):
            return True
        return not (text.endswith(",") or ",)" in text or text.endswith("("))

    return [text for text in dict.fromkeys(results) if complete(text)]


BLOCKS = {
    "for": ["FOR i% = 1 TO 3 STEP 1", "synN% = synN% + i%", "NEXT i%"],
    "for-bare": ["FOR i% = 1 TO 3", "NEXT"],
    "while": ["WHILE synN% < 3", "synN% = synN% + 1", "WEND"],
    "do": ["DO", "synN% = synN% + 1", "LOOP WHILE synN% < 3"],
    "do-until": ["DO UNTIL synN% >= 3", "synN% = synN% + 1", "LOOP"],
    "do-while": ["DO WHILE synN% < 3", "IF synN% = 2 THEN EXIT DO", "synN% = synN% + 1", "LOOP"],
    "do-loop-until": ["DO", "synN% = synN% + 1", "LOOP UNTIL synN% = 3"],
    "if": ["IF synN% = 1 THEN", "PRINT 1", "ELSEIF synN% = 2 THEN", "PRINT 2", "ELSE", "PRINT 3", "END IF"],
    "if-single": ["IF synN% = 1 THEN PRINT 1 ELSE PRINT 2"],
    "select": ["SELECT CASE synN%", "CASE 1, 2", "PRINT 1", "CASE 3 TO 5", "PRINT 2",
               "CASE IS > 5", "PRINT 3", "CASE ELSE", "PRINT 4", "END SELECT"],
    "declarations": ["DIM synDecl AS INTEGER", "REDIM synDynamic(1 TO 3) AS DOUBLE",
                     "synDynamic(1) = 2", "ERASE synDynamic"],
}


def layout(lines, mode):
    if mode == "plain":
        return list(lines)
    if mode == "numbered":
        return [f"{10 * (i + 1)} {line}" for i, line in enumerate(lines)]
    if mode == "labelled":
        result = []
        for i, line in enumerate(lines):
            if line.endswith(":"):
                result.append(line)
            else:
                result.append(f"synL{i}: {line}")
        return result
    if mode == "colon":
        # A leading statement exercises the colon even for one-line cases.
        # Keep block IF headers on their own physical lines. A single-line
        # IF owns everything up to EOL, including subsequent colons.
        result = []
        current = ["synPad% = 0"]
        for line in lines:
            if line.startswith(("ELSE", "END IF")) and current:
                result.append(": ".join(current))
                current = []
            current.append(line)
            if line.startswith(("IF ", "ELSE")):
                result.append(": ".join(current))
                current = []
        if current:
            result.append(": ".join(current))
        return result
    raise ValueError(mode)


def make_program(lines, mode, token=None):
    body = list(lines)
    text = "\n".join(body)
    # Include only the setup this test needs, so unrelated runtime code does
    # not hide a missing include.
    prelude = []
    needed = [
        ("synArr%", "DIM synArr%(100)"),
        ("synS$", 'synS$ = "abcdefgh"'),
        ("synT$", 'synT$ = "ijklmnop"'),
        ("synN%", "synN% = 1"),
        ("synM%", "synM% = 2"),
    ]
    for name, declaration in needed:
        if re.search(re.escape(name), text):
            prelude.append(declaration)
    if re.search(r"\b(READ|RESTORE)\b", text):
        prelude.append("DATA 1, 2")
    footer = []
    error_context = bool(re.search(r"\bRESUME\b", text))
    label = bool(re.search(r"\bsynLabel\b", text))
    if error_context:
        prelude.append("ON ERROR GOTO synHandler")
    if error_context or label:
        footer.append("END")
    if error_context:
        footer.extend(["synHandler:", "RESUME NEXT"])
    if label:
        footer.extend(["synLabel:", "DATA 3, 4"])

    if token == "RETURN":
        full = prelude + ["GOSUB synSub", "END", "synSub:"]
    else:
        full = prelude

    if mode == "numbered":
        full = full + body + footer
        labels = {}
        for i, line in enumerate(full):
            if re.fullmatch(r"syn\w+:", line):
                labels[line[:-1]] = str(10 * (i + 1))
        result = []
        for i, line in enumerate(full):
            if re.fullmatch(r"syn\w+:", line):
                # References use this line number.
                line = "REM"
            else:
                pieces = re.split(r'("[^"]*")', line)
                for n in range(0, len(pieces), 2):
                    pieces[n] = re.sub(r"\bsyn(?:Sub|Handler|Label)\b",
                                       lambda m: labels[m.group()], pieces[n])
                line = "".join(pieces)
            result.append(f"{10 * (i + 1)} {line}")
        return "\n".join(result) + "\n"

    return "\n".join(full + layout(body, mode) + footer) + "\n"


def generate(root, layouts):
    cases = []
    errors = []
    definitions = 0
    files = sorted((root / "language").glob("*.hh"))
    if not files:
        raise SystemExit(f"No language/*.hh files found in {root}")
    seen = set()

    def add(name, origin, pattern, lines, token=None):
        for mode in layouts:
            source = make_program(lines, mode, token)
            if source in seen:
                continue
            seen.add(source)
            cases.append({
                "name": f"{name}-{mode}",
                "origin": origin,
                "pattern": pattern,
                "layout": mode,
                "syntax": "\n".join(lines),
                "source": source,
                "token": token,
            })

    for path in files:
        tokens = []
        for lineno, line in enumerate(path.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
            m = re.match(r"//\$(TOKEN|STATEMENT|NUM_FUNCTION|STR_FUNCTION)(.*)", line)
            if not m:
                continue
            directive, value = m.groups()
            value = value.strip()
            if directive == "TOKEN":
                words = value.split()
                tokens = [" ".join(words)] if len(words) == 2 else words
                continue
            origin = f"language/{path.name}:{lineno}"
            if not tokens:
                errors.append({"origin": origin, "error": "syntax definition without a token"})
                continue
            for ti, token in enumerate(tokens):
                definitions += 1
                try:
                    texts = expand(token, directive, value)
                except (PatternError, IndexError) as e:
                    errors.append({"origin": origin, "error": str(e)})
                    continue
                for vi, text in enumerate(texts):
                    suffix = f"-t{ti}" if ti else ""
                    add(f"{path.stem}-{lineno}{suffix}-{vi}", origin, f"{token} {value}".strip(), [text], token)

    for name, lines in BLOCKS.items():
        add("block-" + name, "tests/qbc-syntax.py", name, lines)
    return cases, errors, definitions


def execute(cmd, cwd, timeout):
    env = dict(os.environ, TMPDIR=str(cwd))
    env.setdefault("SDL_VIDEODRIVER", "dummy")
    try:
        p = subprocess.Popen(cmd, cwd=cwd, env=env, stdin=subprocess.DEVNULL,
                             stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                             start_new_session=True)
    except OSError as e:
        return None, str(e)
    try:
        out, err = p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        p.communicate()
        return None, "timeout"
    text = err.decode(errors="replace")
    return p.returncode, text


def check(qbc, case, native, timeout, save):
    with tempfile.TemporaryDirectory(prefix="qbc-syntax-") as tmp:
        d = Path(tmp)
        (d / "case.bas").write_text(case["source"], encoding="ascii")
        code, err = execute([str(qbc), "-EE", "-fdiagnostics-color=never", "-flines", "case.bas"], d, timeout)
        stage = "translate"
        if code == 0 and re.search(r"Unsupported parameter index:|\bError:", err):
            code = 1
        if code == 0 and native:
            code, err = execute([str(qbc), "-fdiagnostics-color=never", "case.bas", "-o", "prog"], d, timeout)
            stage = "native"
        if code == 0:
            status = "PASS"
        elif code is None:
            status = "TIMEOUT" if err == "timeout" else "ERROR"
        elif code < 0:
            status = "CRASH"
        else:
            status = "FAIL"
        result = dict(case, status=status, stage=stage, diagnostic=clean(err))
        if save and status != "PASS":
            dest = Path(save)
            dest.mkdir(parents=True, exist_ok=True)
            (dest / (case["name"] + ".bas")).write_text(case["source"], encoding="ascii")
        return result


def native_batch(qbc, batch, timeout, save):
    """Compile a group together; split a failing group to isolate failures."""
    if len(batch) == 1:
        c = batch[0]
        if c["status"] != "PASS":
            return [c]
        return [check(qbc, c, True, timeout, save)]

    passages = []
    for c in batch:
        lines = c["syntax"].splitlines()
        passages.extend(layout(lines, c["layout"]) if c["layout"] != "numbered" else lines)
    mode = batch[0]["layout"]
    if mode == "numbered":
        source = make_program(passages, "numbered")
    else:
        source = make_program(passages, "plain")
    with tempfile.TemporaryDirectory(prefix="qbc-syntax-batch-") as tmp:
        d = Path(tmp)
        (d / "case.bas").write_text(source, encoding="ascii")
        code, err = execute([str(qbc), "-fdiagnostics-color=never", "-O0", "case.bas", "-o", "prog"], d, timeout)
    if code == 0 and not re.search(r"Unsupported parameter index:", err):
        return [dict(c, stage="native") for c in batch]
    mid = len(batch) // 2
    return (native_batch(qbc, batch[:mid], timeout, save)
            + native_batch(qbc, batch[mid:], timeout, save))


def clean(text):
    return re.sub(r"\x1b\[[0-9;]*m", "", text).strip()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("qbc", nargs="?", default="./qbc")
    ap.add_argument("--root", type=Path, default=Path(__file__).resolve().parent.parent,
                    help="qbc source directory (default: parent of this script's directory)")
    ap.add_argument("--filter", default="", help="regular expression matched against test name and origin")
    ap.add_argument("--layouts", default="plain,numbered",
                    help="comma-separated: plain, numbered, labelled, colon")
    ap.add_argument("--native", action="store_true", help="also run the C++ compiler and linker")
    ap.add_argument("--separate", action="store_true",
                    help="with --native, compile every test as a separate program")
    ap.add_argument("--list", action="store_true", help="print generated tests without compiling")
    ap.add_argument("--json", type=Path, help="write all results to a JSON file")
    ap.add_argument("--save-failures", type=Path, help="save failing BASIC programs in this directory")
    ap.add_argument("-j", type=int, default=os.cpu_count() or 1)
    ap.add_argument("--timeout", type=float, default=60)
    args = ap.parse_args()
    layouts = args.layouts.split(",")
    if any(x not in ("plain", "numbered", "labelled", "colon") for x in layouts):
        ap.error("unknown layout")
    if args.j < 1:
        ap.error("-j must be positive")
    try:
        flt = re.compile(args.filter)
    except re.error as e:
        ap.error(str(e))

    cases, errors, definitions = generate(args.root, layouts)
    cases = [c for c in cases if flt.search(c["name"]) or flt.search(c["origin"])]
    for e in errors:
        print(f"ERROR {e['origin']}: {e['error']}")
    if args.list:
        for c in cases:
            print(f"{c['name']}: " + c["syntax"].replace("\n", " | "))
        print(f"{len(cases)} cases from {definitions} definitions and {len(BLOCKS)} control-flow blocks")
        return int(bool(errors))
    if not cases:
        print("No matching tests")
        return 1
    qbc = Path(args.qbc).resolve()
    if not qbc.is_file() or not os.access(qbc, os.X_OK):
        ap.error("Pass a path to the built qbc executable")

    counts = Counter()
    results = []

    # Labelled layouts are grouped as well, but each block would otherwise reuse
    # the same label names. Test labelled blocks separately.
    groups = []
    if args.native and not args.separate:
        groups_by_layout = {}
        size = 40
        for c in cases:
            key = (c["layout"], c["origin"].split(":")[0])
            if c["token"] == "RETURN" or c["layout"] == "labelled":
                groups.append([c])
                continue
            g = groups_by_layout.get(key)
            if g is None or len(g) >= size:
                g = []
                groups_by_layout[key] = g
                groups.append(g)
            g.append(c)
    else:
        groups = [[c] for c in cases]

    def run_group(group):
        if not args.native:
            return [check(qbc, c, False, args.timeout, args.save_failures) for c in group]
        translated = [check(qbc, c, False, args.timeout, args.save_failures) for c in group]
        ok = [c for c in translated if c["status"] == "PASS"]
        failed = [c for c in translated if c["status"] != "PASS"]
        if ok:
            ok = native_batch(qbc, ok, max(args.timeout, 120) if len(ok) > 1 else args.timeout, save=args.save_failures)
        by_name = {r["name"]: r for r in ok + failed}
        return [by_name[c["name"]] for c in group]

    with ThreadPoolExecutor(max_workers=args.j) as pool:
        for r in (item for group in pool.map(run_group, groups) for item in group):
            counts[r["status"]] += 1
            results.append(r)
            if r["status"] != "PASS":
                lines = [l for l in r["diagnostic"].splitlines()
                         if "warning:" not in l.lower()]
                summary = next((l for l in lines if re.search(
                    r"(?:^|:\s*|\s)(?:fatal )?error:|Unsupported parameter index:", l, re.I)
                    or "undefined reference" in l), lines[0] if lines else "")
                print(f"{r['status']:7} {r['name']} ({r['origin']}, {r['stage']}): "
                      f"{r['syntax'].replace(chr(10), ' | ')}\n        {summary}", flush=True)
    if args.json:
        args.json.write_text(json.dumps({"results": results, "generation_errors": errors}, indent=2) + "\n")
    print(f"{counts['PASS']}/{len(cases)} passed "
          f"({definitions} syntax definitions; "
          + ", ".join(f"{k} {v}" for k, v in sorted(counts.items())) + ")")
    return int(bool(errors) or counts["PASS"] != len(cases))


if __name__ == "__main__":
    raise SystemExit(main())
