#!/usr/bin/env python3
"""Generate DOS-sized WRITE tests and compare QBasic captures with native qbc output.

    python3 tests/qbc-write.py generate DOSWRITE
    python3 tests/qbc-write.py native ./qbc NATIVE -j4
    # In DOSBox, run RUN.BAT from DOSWRITE with QBASIC.EXE on PATH.
    python3 tests/qbc-write.py compare DOSWRITE NATIVE --jsonl write.jsonl

Use the same script and --max-bytes setting for all three commands.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
import hashlib
from itertools import product
import json
import os
from pathlib import Path
import subprocess
import tempfile

ATOMS = ('1!', '-1.', '-1.3!', '-999999999!', '32767', '-32768', '5%', '-9999999!',
         '3.41516161161616#', '3.41516161161616', '"cat"', '""', '"a,b"', '" x "',
         'STR$(1!)', 'STR$(5%)', 'STR$(-9999999!)', 'STR$(32767)', 'STR$(-32768)',
         'STR$(3.41516161161616#)', 'STR$(3.41516161161616)')
SETUP = ('DIM qfix AS STRING * 6', 'qfix = "ab"', 'qi% = -123', 'ql& = 12345678',
         'qs! = -.125', 'qd# = 1.23456789012345#', 'qt$ = "X,Y"')
EXTRA = (
    'qi%,ql&,qs!,qd#,qt$,qfix', 'qfix,qt$,qd#,qs!,ql&,qi%',
    'qi%,qi%+1,ql&-1,qs!*2,qd#/3#', 'qt$+qt$,LEFT$(qt$,2),RIGHT$(qt$,2)',
    '1=1,1=2,1/3,1#/3#,CINT(1.5),STR$(.125),7 MOD 3',
    '0%,0&,0!,0#', '-32768,32767,2147483647&,-2147483647&-1',
    '&H7FFF,&HFFFF,&H10000', '1E-05,1D-05,1D+20,1E+20',
    '1.234567!,1.23456789!,1.234567890123456#', '"" ,"" ,""', 'SPACE$(3)," ","  a  "',
    'CHR$(34)', '"a"+CHR$(34)+"b","c,d"', 'CHR$(34)+CHR$(34)',
    'CHR$(0),"a"+CHR$(0)+"b"', 'CHR$(9),CHR$(13),CHR$(10),CHR$(13)+CHR$(10)',
    '"X","Y","XY","YX","<newline>"', 'STRING$(255,65)', '1,2,3,4,5,6,7,8,9,10',
) + tuple('STRING$(%d,65),42' % n for n in (0,1,13,14,15,39,40,41,75,76,77,78,79,80,81,127,128)) + tuple(
    sign + value + suffix
    for value in ('.1','.125','.00009999','.0001','.9999999','1.000001','9999999','10000000',
                  '999999999','123456.123','123456789012345','999999999999999')
    for sign in ('','-') for suffix in ('!','#'))


def expressions():
    for length in range(4):
        for fields in product(ATOMS, repeat=length):
            yield ','.join(fields)
    yield from EXTRA


@dataclass
class Batch:
    name: str
    source: bytes
    rows: list
    header: bytes


def lines(items):
    return ''.join(line+'\r\n' for line in items).encode('ascii')


def batches(limit):
    first_extra = 1 + sum(len(ATOMS)**n for n in range(4))
    for file in (False,True):
        kind = 'F' if file else 'C'
        write = 'WRITE #1,' if file else 'WRITE'
        mark = 'PRINT #1,' if file else 'PRINT'
        seq = 0
        group = []
        def pack():
            name = f'{kind}{seq:04d}'
            body = b''.join(r[2] for r in group)
            # Detect switched, stale or partial captures before comparing values.
            digest = hashlib.sha256(lines(SETUP)+body).hexdigest()[:12]
            header = f'~{name}-{digest}~'
            prefix = ([f'OPEN "{name}.TXT" FOR OUTPUT AS #1'] if file else [])
            prefix += list(SETUP) + [f'{mark} "{header}"']
            suffix = (['CLOSE #1'] if file else []) + ['SYSTEM']
            source = lines(prefix) + body + lines(suffix)
            if len(source)>limit or max(map(len,source.splitlines()))>240:
                raise ValueError(f'{name} exceeds source size or line limit')
            return Batch(name,source,group,header.encode('ascii'))

        used = len(pack().source)
        for i,expr in enumerate(expressions(),1):
            statement = (write+' '+expr).rstrip()
            tag = f'~{kind}{i:05d}~'
            pair = lines([statement, f'{mark} "{tag}"'])
            # Also cap tokenized program complexity independently of byte count.
            if group and (used+len(pair)>limit or len(group)>=400 or i in (2,first_extra)):
                yield pack()
                seq += 1
                group = []
                used = len(pack().source)
            group.append((i,statement,pair,tag.encode('ascii')))
            used += len(pair)
        if group:
            yield pack()


def generate(root, groups):
    root.mkdir(parents=True,exist_ok=False)
    commands = ['@ECHO OFF']
    for b in groups:
        (root/(b.name+'.BAS')).write_bytes(b.source)
        command = f'QBASIC /RUN {b.name}.BAS'
        if b.name.startswith('C'):
            command += f' > {b.name}.TXT'
        commands.extend(['ECHO '+b.name,command])
    (root/'RUN.BAT').write_bytes(lines(commands))


def native(qbc, root, b):
    with tempfile.TemporaryDirectory() as work:
        path = Path(work)
        (path/'test.bas').write_bytes(b.source)
        for cmd in ([qbc,'test.bas','-o','program'],['./program']):
            p = subprocess.run(cmd,cwd=path,capture_output=True,stdin=subprocess.DEVNULL,
                               env=dict(os.environ,TMPDIR=work),timeout=120)
            if p.returncode:
                raise RuntimeError(f'{b.name} {cmd[0]} returned {p.returncode}: '+p.stderr.decode(errors='replace')[-900:])
        output = b.name+'.TXT'
        data = (path/output).read_bytes() if b.name.startswith('F') else p.stdout
        (root/output).write_bytes(data)
        list(records(b,data))
        return b.name


def records(batch, data):
    # Only remove the record-ending CR from CRLF. Embedded CR, LF, NUL,
    # spaces and quotes are data. Marker IDs never occur in our expressions.
    if not data.startswith(batch.header):
        raise ValueError(f'{batch.name}: wrong capture header or QBasic did not run')
    start = len(batch.header)
    if data[start:start+2]==b'\r\n':
        eol = b'\r\n'
    elif data[start:start+1]==b'\n':
        eol = b'\n'
    else:
        raise ValueError(f'{batch.name}: invalid header terminator')
    start += len(eol)
    for i,statement,_,tag in batch.rows:
        stop = data.find(tag+eol,start)
        if stop<0:
            raise ValueError(f'{batch.name}: missing marker {tag!r} after {statement}')
        record = data[start:stop]
        if record.endswith(eol):
            record = record[:-len(eol)] + b'\n'
        yield record
        start = stop+len(tag)+len(eol)
    if start!=len(data):
        raise ValueError(f'{batch.name}: {len(data)-start} unexpected trailing bytes')


def compare(qb, qbc, groups, report):
    sources = [{p.name.upper():p for p in root.iterdir()} for root in (qb,qbc)]
    failures = 0
    for kind in ('C','F'):
        matches = different = missing = 0
        for b in groups:
            if b.name[0]!=kind:
                continue
            try:
                pair = []
                for root,files in zip((qb,qbc),sources):
                    path = files.get(b.name+'.TXT')
                    if path is None:
                        raise ValueError(f'{root}: missing {b.name}.TXT')
                    try:
                        pair.append(list(records(b,path.read_bytes())))
                    except ValueError as exc:
                        raise ValueError(f'{path}: {exc}') from exc
            except ValueError as exc:
                missing += len(b.rows)
                print(exc)
                if report:
                    print(json.dumps(dict(batch=b.name,error=str(exc),unscored=len(b.rows))),file=report)
                continue
            for (i,statement,_,_),a,c in zip(b.rows,*pair):
                if a==c:
                    matches += 1
                else:
                    different += 1
                    if different<=10:
                        print(f'{b.name} row {i} {statement}  QB={a!r}  qbc={c!r}')
                if report:
                    print(json.dumps(dict(batch=b.name,row=i,source=statement,qbasic=a.decode('latin1'),
                                          qbc=c.decode('latin1'),match=a==c)),file=report)
        print(f'{"WRITE" if kind=="C" else "WRITE #1"}: {matches} matched, {different} different, {missing} unscored')
        failures += different + missing
    return int(bool(failures))


def main():
    parser = argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='cmd', required=True)
    for cmd in ('generate','native','compare'):
        p = sub.add_parser(cmd)
        if cmd=='native':
            p.add_argument('qbc',type=Path)
            p.add_argument('-j',type=int,default=2)
        if cmd=='compare':
            p.add_argument('dos',type=Path)
            p.add_argument('--jsonl',type=Path)
        p.add_argument('directory',type=Path)
        p.add_argument('--max-bytes',type=int,default=24000)
    args = parser.parse_args()
    if not 1024<=args.max_bytes<=30000:
        parser.error('choose --max-bytes from 1024 to 30000')
    groups = list(batches(args.max_bytes))
    print(f'{len(groups)} programs, {sum(len(b.rows) for b in groups)} records, '
          f'largest source {max(len(b.source) for b in groups)} bytes',flush=True)
    if args.cmd=='generate':
        generate(args.directory,groups)
    elif args.cmd=='native':
        qbc = args.qbc.resolve()
        if not qbc.is_file() or args.j<1:
            parser.error('supply a compiler and positive job count')
        args.directory.mkdir(parents=True,exist_ok=False)
        with ThreadPoolExecutor(args.j) as pool:
            jobs = [pool.submit(native,qbc,args.directory,b) for b in groups]
            errors = 0
            for job in jobs:
                try:
                    print(job.result(), 'OK',flush=True)
                except (RuntimeError,ValueError,OSError,subprocess.TimeoutExpired) as exc:
                    errors += 1
                    print(exc,flush=True)
            return int(bool(errors))
    elif args.jsonl:
        with args.jsonl.open('x',encoding='utf-8') as out:
            return compare(args.dos,args.directory,groups,out)
    else:
        return compare(args.dos,args.directory,groups,None)
    return 0


if __name__=='__main__':
    raise SystemExit(main())
