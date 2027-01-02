#!/usr/bin/env python3
"""Run small QuickBASIC programs against a built qbc on a POSIX host.

    python3 tests/qbc-regressions.py ./qbc
    python3 tests/qbc-regressions.py ./qbc fields close echo-line
    python3 tests/qbc-regressions.py --list

Each test gets its own temporary directory. No source rewriting or external
packages. Run from the root of the source tree.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
import os
from pathlib import Path
import re
import resource
import subprocess
import tempfile


@dataclass
class Case:
    source: str
    expected: object = None      # bytes, predicate, or None for compile-only
    output: str = "out"
    data: bytes = b""           # input file, also redirected to stdin
    diagnostic: bytes = b""
    initial: bytes = b""        # preexisting output file, when nonempty
    warnings: object = None      # optional list of (source line, message prefix)
    present: tuple = ()          # required and forbidden text in qbc -EE output
    absent: tuple = ()
    counts: tuple = ()           # (snippet, exact occurrence count)


def numbers(*values):
    return lambda b: tuple(map(float, b.split())) == values


def concat_reuse_output(output):
    first = b"[" + 80*b"x" + b"]"
    second = first + b"yz[xx"
    third = b"yz" + second + second
    return output.splitlines() == [first, second, third, b"yz"+third+b"!", b"yz"]


# Echo the rejected and accepted lines verbatim, including leading space.
retry = b"give number? moi\n\nRedo from start\ngive number?  5\n 5 \n"


OUT = 'OPEN "out" FOR OUTPUT AS #2\n'
IN = 'OPEN "in" FOR INPUT AS #1\n'
CASES = {
    "empty-then": Case("""DIM flag AS _UNSIGNED _BYTE
flag = 1
IF flag THEN ELSE PRINT 99
flag = 0
IF flag THEN ELSE PRINT 42
IF flag THEN
ELSEIF 1 THEN
 PRINT 7
END IF
""", numbers(42, 7), "stdout"),
    # Both MOD results are integers, so / needs floating-point promotion.
    "mod-division": Case("""DIM n AS INTEGER
n = 7
PRINT (n MOD 4) / (n MOD 5)
""", numbers(1.5), "stdout"),
    "bitwise-float-operands": Case("""DIM n AS INTEGER, iobyte AS INTEGER, res AS INTEGER, rhs AS SINGLE, f AS SINGLE, d AS DOUBLE
n = 3
iobyte = 1
iobyte = iobyte OR (2& ^ n)
PRINT iobyte
res = iobyte OR 2!
PRINT res
iobyte = iobyte OR 2#
PRINT iobyte
rhs = 3.2
iobyte = iobyte AND rhs
PRINT iobyte
iobyte = iobyte XOR (2& ^ n)
PRINT iobyte
f = 2.6
f = f OR 4
PRINT f
d = 7.2
d = d AND 3
PRINT d
f = f XOR 2.2
PRINT f
n = -2
iobyte = iobyte OR (2& ^ n)
PRINT iobyte
PRINT NOT 2!; iobyte AND 3#; iobyte MOD 4!
""", numbers(9,11,11,3,11,7,3,5,11,-3,3,3), "stdout"),
    "until-nonzero": Case(
        'n%=0\n'
        'DO\n'
        ' n%=n%+1\n'
        ' IF n%>3 THEN EXIT DO\n'
        'LOOP UNTIL 1\n'
        'PRINT n%\n'
        'n%=0\n'
        'DO UNTIL 2\n'
        ' n%=n%+1\n'
        ' IF n%>3 THEN EXIT DO\n'
        'LOOP\n'
        'PRINT n%\n'
        'n%=0\n'
        'DO\n'
        ' n%=n%+1\n'
        ' IF n%>3 THEN EXIT DO\n'
        'LOOP UNTIL .25\n'
        'PRINT n%\n'
        'n%=0\n'
        'DO\n'
        ' n%=n%+1\n'
        'LOOP UNTIL n%=3\n'
        'PRINT n%\n'
        'PRINT NOT 1\n'
        'v!=.125\n'
        'n%=0\n'
        'DO UNTIL v!\n'
        ' n%=n%+1\n'
        ' IF n%>3 THEN EXIT DO\n'
        'LOOP\n'
        'PRINT n%\n'
        'n%=0\n'
        'DO UNTIL n%\n'
        ' n%=n%+1\n'
        ' IF n%>3 THEN EXIT DO\n'
        'LOOP\n'
        'PRINT n%\n',
        numbers(1,0,1,3,-2,0,1), "stdout"),
    "run-from-sub": Case(
        'DECLARE SUB restart ()\nDECLARE SUB nested ()\n'
        'DATA 42,99\nREAD n%\na%=7\nCALL nested\nPRINT 666\nEND\n'
        '10 READ n%\nPRINT a%,n%\nEND\n'
        'SUB nested\ns$=STRING$(256,65)\nCALL restart\nPRINT 777\nEND SUB\n'
        'SUB restart\nRUN 10\nEND SUB\n', numbers(0,42), "stdout"),
    "run-sub-start": Case(
        'DECLARE SUB restart ()\nLINE INPUT s$\nIF s$="again" THEN CALL restart\n'
        'PRINT s$\nEND\nSUB restart\nRUN\nEND SUB\n',
        b"again\ndone\ndone\n", "stdout", data=b"again\ndone\n"),
    "run-sub-name": Case(
        'DECLARE SUB restart ()\nCALL restart\nEND\nhere:\nPRINT 42\nEND\n'
        'SUB restart\nRUN here\nEND SUB\n', numbers(42), "stdout"),
    "run-sub-error": Case(
        'DECLARE SUB restart ()\nON ERROR GOTO caught\nERROR 5\nEND\n'
        'caught:\nCALL restart\nRESUME NEXT\n10 PRINT ERR\nEND\n'
        'SUB restart\nRUN 10\nEND SUB\n', numbers(0), "stdout"),
    "empty-file-semicolon": Case(
        OUT + 'PRINT #2, "one";\nPRINT #2, ;\nPRINT #2, ; : PRINT #2, "two"\n'
        'PRINT #2,\nCLOSE\n', b"onetwo\n\n"),
    "bin-strings": Case(
        'n%=-1\nPRINT _BIN$(n%)\nPRINT _BIN$(0)\nPRINT _BIN$(13)\n'
        'PRINT LEN("abc")\n', b"1111111111111111\n0\n1101\n 3 \n", "stdout"),
    "nonfinite-fold": Case('PRINT _ATANH(1)\nPRINT _ATANH(-1)\nPRINT _ATANH(2)\n'),
    "randomize-prompt": Case('RANDOMIZE\nPRINT "ok"\n',
        lambda b: b.endswith(b"47\nok\n"), "stdout", data=b"47\n"),
    "mkdir-rmdir": Case('MKDIR "d"\nRMDIR "d"\nPRINT 1\n', numbers(1), "stdout"),
    "rmdir-file": Case(
        'ON ERROR GOTO caught\nRMDIR "in"\nEND\ncaught:\nPRINT ERR\nRESUME NEXT\n',
        numbers(75), "stdout", data=b"file"),
    "unsupported-native": Case(
        'ON ERROR GOTO caught\nCOM(1) ON\nON KEY(1) GOSUB here\n'
        'TIMER STOP\nPEN ON\nSTRIG(1) OFF\n_SNDPLAY 1\nLPRINT "x"\nEND\n'
        'here:\nRETURN\ncaught:\nPRINT ERR\nRESUME NEXT\n',
        numbers(73,73,73,73,68), "stdout",
        warnings=[(2,"COM "), (5,"PEN "),
                  (6,"STRIG "), (7,"_SNDPLAY "), (8,"LPRINT ")]),
    "event-errors": Case(
        'ON ERROR GOTO caught\nON KEY(15) GOSUB 0\nON TIMER(1) GOSUB 0\n'
        'ON TIMER(0) GOSUB done\nKEY 15,"bad"\nKEY(26) OFF\n'
        'ON KEY(0) GOSUB done\nON TIMER(86401) GOSUB done\n'
        'ON PLAY(33) GOSUB done\nEND\ndone:\nRETURN\ncaught:\nPRINT ERR\nRESUME NEXT\n',
        numbers(5,5,5,5,5,5), "stdout"),
    "warning-overloads": Case(
        '10 PRINT TIMER\nPLAY "P4"\nPAINT (1,1),2\nWIDTH #1,80\n'
        'OPEN "out" FOR OUTPUT AS #1\nOPEN "O",2,"other"\nRUN 10\n'
        'RUN "file"\nPAINT (1,1),"tile"\nPRINT PLAY(0)\n'
        'OPEN "o",3,"con:"\nPRINT _SNDOPEN("x"),_SNDOPEN("y")\n'
        'SHELL\nON PLAY(1) GOSUB 10\nOPEN "scrn:" FOR OUTPUT AS #4\n',
        warnings=[(8,"RUN "), (9,"PAINT "), (11,"OPEN for device CON:"),
                  (12,"_SNDOPEN "), (12,"_SNDOPEN "), (13,"SHELL "),
                  (15,"OPEN for device SCRN:")]),
    "display-handle": Case(
        'a&=_NEWIMAGE(32,32,13)\nb&=_NEWIMAGE(64,64,32)\n'
        'SCREEN a&\nPSET (2,2),5\n_DISPLAY\nSCREEN b&\n_DISPLAY\n'
        'SCREEN a&\nPRINT a&,b&,POINT(2,2)\n', numbers(-2,-3,5), "stdout"),
    "wait-optional": Case("WAIT 1, 1\n"),
    "wait-mask": Case(
        # Emulated palette port reads zero, so this exits immediately.
        "WAIT &H3C9, 1, 1\nPRINT 1\n", numbers(1), "stdout"),
    "empty-file-output": Case(
        OUT + 'PRINT #2,\nWRITE #2, : PRINT #2, "ok"\nCLOSE\n', b"\n\nok\n"),
    "run-start": Case(
        'LINE INPUT s$\nIF s$="again" THEN RUN\nPRINT s$\n', b"again\ndone\ndone\n", "stdout",
        data=b"again\ndone\n"),
    "run-declared": Case('DIM path AS STRING\nRUN path + ".bas"\n'),
    "run-constant": Case('CONST path = "another.bas"\nRUN path\n'),
    "run-label": Case(
        'a%=7\nRUN target\nPRINT 99\ntarget:\nPRINT a%\n', numbers(0), "stdout"),
    "run-number": Case(
        '10 a%=7\n20 RUN 40\n30 PRINT 99\n40 PRINT a%\n', numbers(0), "stdout"),
    "run-file": Case(
        'f$="another.bas"\nON ERROR GOTO caught\nRUN f$\nEND\n'
        'caught:\nPRINT ERR\nRESUME done\ndone:\nEND\n', numbers(73), "stdout"),
    "numbered-select": Case("\n".join([
        "GOTO 10",
        "5 PRINT 99",
        "10 SELECT CASE 2 ' select",
        "20",
        "30 CASE 1",
        "40 PRINT 1",
        "50 CASE 2",
        "60 PRINT 2",
        "70 CASE ELSE",
        "80 PRINT 3",
        "90 END SELECT",
        "100 PRINT 4"]), numbers(2,4), "stdout"),
    "labelled-select": Case("\n".join([
        "PRINT 0",
        "GOTO first",
        "SELECT CASE 2",
        "first: CASE 2",
        "PRINT 2",
        "last: END SELECT",
        "PRINT 3"]), numbers(0,2,3), "stdout"),
    "select-else-only": Case("\n".join([
        "SELECT CASE 3",
        "CASE ELSE",
        "PRINT 1",
        "END SELECT",
        "10 SELECT CASE 3.5",
        "20 CASE ELSE",
        "30 PRINT 2",
        "40 END SELECT",
        'SELECT CASE "abc"',
        "CASE ELSE",
        "PRINT 3",
        "END SELECT",
        "50 SELECT CASE 4",
        "60 END SELECT",
        "PRINT 4"]), numbers(1,2,3,4), "stdout"),
    "select-else-first": Case("SELECT CASE 1\nCASE ELSE, 5\nEND SELECT",
                              diagnostic=b"CASE ELSE must stand alone"),
    "select-else-last": Case("SELECT CASE 1\nCASE 5, ELSE\nEND SELECT",
                             diagnostic=b"CASE ELSE must stand alone"),
    "select-number-after-colon": Case(
        "SELECT CASE 2: 20 CASE 2: PRINT 2\nEND SELECT",
        diagnostic=b"Expected:"),
    "numbered-next": Case('10 FOR a% = 1 TO 10\n40 NEXT\n50 PRINT a%', numbers(11), "stdout"),
    "string-slices": Case('s$="abc"\nn%=2\nPRINT LEFT$(s$,2)="ab"; LEFT$(s$,n%)="ab"\n'
                          'PRINT MID$(s$,2)="bc"; MID$(s$,7,1)=""; MID$(LEFT$(s$,2),2,3)="b"',
                          numbers(-1,-1,-1,-1,-1), "stdout"),
    "sub-arity": Case('DECLARE SUB demo (a%)\nSUB demo (a%, b%)\nEND SUB',
                      diagnostic=b"Parameter count does not match declaration"),
    "param-suffix": Case('DECLARE SUB show (s$)\nCALL show("abc")\nSUB show (Text$)\n'
                         'FOR Text = 1 TO LEN(Text$)\nPRINT MID$(Text$,Text,1);\nNEXT\nEND SUB',
                         b"abc", "stdout"),
    "duplicate-case": Case('s$ = ""\nSELECT CASE s$\nCASE "": PRINT "first"\n'
                           'CASE "": PRINT "second"\nEND SELECT', b"first\n", "stdout"),
    "clear-main": Case('a%=13\nCLEAR\nPRINT a%', numbers(0), "stdout"),
    "key-flags": Case('DEF SEG = 0\nPOKE 1047, 32\nPRINT PEEK(1047)', numbers(32), "stdout"),
    "offset-types": Case(
        "DIM a AS _OFFSET, b AS _UNSIGNED _OFFSET\n"
        "DIM c%&(2), d~%&(2)\n"
        "a=-5000000000: b=5000000000: c%&(1)=a: d~%&(1)=b\n"
        "WRITE a,b,c%&(1),d~%&(1)",
        b"-5000000000,5000000000,-5000000000,5000000000\n", "stdout"),
    "width-suffixes": Case(
        'a`3=-3: a~`4=15: c`=1: d$5="ab"\n'
        'DIM names$12(1)\nnames$12(1)="abcdefghijklmnop"\n'
        'WRITE a`3,a~`4,c`,d$5,names$12(1)',
        b'-3,15,1,"ab   ","abcdefghijkl"\n', "stdout"),
    "width-overflow": Case("PRINT 1\nDIM t$99999999999999999999",
                           diagnostic=b"STRING/_BIT length must be 1..65535"),
    "bit-output": Case('DIM a AS _UNSIGNED _BIT*4\nDIM b AS _BIT*4\na=21:b=-3\n'
                       'PRINT a;b\nWRITE a,b,STR$(a)', b' 5 -3 \n5,-3," 5"\n',"stdout"),
    "device-path": Case('ON ERROR GOTO caught\nOPEN "scrn:" FOR OUTPUT AS #1\nEND\n'
                        'caught:\nPRINT ERR\nRESUME done\ndone:\nEND',numbers(73),"stdout"),
    "palette": Case("""SCREEN 9
DIM colors&(15)
colors&(1)=46
PALETTE USING colors&
PSET (10,10),1
PALETTE
PRINT POINT(10,10)
REDIM other%(15)
other%(0)=-1
PALETTE USING other%
PRINT POINT(10,10)""",numbers(1,1),"stdout"),
    "empty-erdev": Case('PRINT ERDEV;LEN(ERDEV$)', numbers(0,0), "stdout"),
    "width-grid": Case('WIDTH 80, 50\nLOCATE 50,1\nWIDTH 40\nLOCATE 50,40\n'
                       'WIDTH ,43\nLOCATE 43,40\nPRINT "ok"',b"ok\n","stdout"),
    "point-map": Case("""SCREEN 13
VIEW (10,20)-(110,120)
WINDOW SCREEN (0,0)-(50,50)
PSET (5,10),2
PRINT POINT(0);POINT(1);POINT(2);POINT(3)
PRINT PMAP(5,0);PMAP(10,1);PMAP(20,2);PMAP(40,3)
WINDOW (0,0)-(50,50)
PSET (5,10),3
PRINT POINT(0);POINT(1);PMAP(10,1);PMAP(100,3)
WINDOW
PRINT POINT(10,20);POINT(10,80)""",numbers(20,40,5,10,20,40,5,10,20,100,100,10,2,3),"stdout"),
    "loc-positions": Case("""OPEN "a" FOR BINARY AS #1
n%=9
PUT #1,4,n%
PRINT LOC(1)
CLOSE
OPEN "b" FOR RANDOM AS #1 LEN=8
PUT #1,3,n%
PRINT LOC(1)
GET #1,2,n%
PRINT LOC(1)
CLOSE
OPEN "c" FOR OUTPUT AS #1
PRINT #1, SPACE$(256);
PRINT LOC(1)
CLOSE""",numbers(5,3,2,2),"stdout"),
    "mbf-unsupported": Case('ON ERROR GOTO caught\ns$=MKSMBF$(1)\nEND\n'
                            'caught:\nPRINT ERR\nRESUME done\ndone:\nEND',numbers(73),"stdout"),
    "draw-unit": Case('SCREEN 13\nDRAW "bm24,8"\nDRAW "c15rd2lu2"\n'
                      'PRINT POINT(25,8);POINT(24,10);POINT(26,8)', numbers(15,15,0), "stdout"),
    "image-ops": Case("""SCREEN 13
DIM pic%(3)
PSET (6,0), 165
PSET (7,1), 255
GET (7,1)-(6,0), pic%
PRINT pic%(0);pic%(1)
PUT (2,2),pic%,PSET
PRINT POINT(2,2);POINT(3,3)
PUT (2,2),pic%
PRINT POINT(2,2)
PUT (2,2),pic%,PRESET
PRINT POINT(2,2)
PUT (2,2),pic%,OR
PRINT POINT(2,2)
PUT (2,2),pic%,AND
PRINT POINT(2,2)
PUT (2,2),pic%,XOR
PRINT POINT(2,2)""", numbers(16,2,165,255,0,90,255,165,0), "stdout"),
    "image-full": Case("""SCREEN 13
DIM bg(16383)
PSET (319,199), 190
GET (0,0)-(319,199),bg
CLS
PUT (0,0),bg
PRINT POINT(319,199)""",numbers(190),"stdout"),
    "image-planes": Case("""REDIM img%(20)
FOR m% = 1 TO 13
IF m% <> 5 AND m% <> 6 THEN
SCREEN m%
PSET (8,1)
GET (0,0)-(8,1),img%
PUT (10,2),img%,PSET
PRINT POINT(18,3);
END IF
NEXT""",numbers(3,1,1,1,15,15,15,1,1,15,15),"stdout"),
    "image-argument": Case("""DECLARE SUB moveimage (pic%())
DIM one%(10)
REDIM two%(10)
SCREEN 13
PSET (0,0), 75
CALL moveimage(one%())
CALL moveimage(two%())
END
SUB moveimage (pic%())
GET (0,0)-(1,1),pic%
PUT (5,5),pic%,PSET
PRINT POINT(5,5)
END SUB""",numbers(75,75),"stdout"),
    "image-size": Case("""ON ERROR GOTO caught
SCREEN 13
DIM pic%(1)
GET (0,0)-(7,7),pic%
pic%(0)=64:pic%(1)=8
PUT (0,0),pic%
END
caught:
PRINT ERR
RESUME NEXT""",numbers(5,5),"stdout"),
    "circle-aspect": Case(
        'SCREEN 9\n'
        'CIRCLE (100,100),40,3,,,-1.57\n'
        'PRINT POINT(140,100);POINT(100,83);POINT(100,82);POINT(100,60)\n'
        'CLS\n'
        'CIRCLE (100,100),40,3,,,-1\n'
        'PRINT POINT(140,100);POINT(100,60);POINT(100,59)\n'
        'CLS\n'
        'CIRCLE (100,100),40,3,,,0\n'
        'PRINT POINT(140,100);POINT(100,100);POINT(100,99)\n'
        'CLS\n'
        'CIRCLE (100,100),40,3,,,2\n'
        'PRINT POINT(120,100);POINT(121,100);POINT(100,60)\n'
        'CLS\n'
        'CIRCLE (100,100),40,3,-1,,1\n'
        'PRINT POINT(100,100)\n',
        numbers(3,3,0,0,3,3,0,3,3,0,3,0,3,3), "stdout"),
    "rgb32-optional-colors": Case("""SCREEN _NEWIMAGE(64,64,32)
COLOR 123,456
PSET (1,1)
PRESET (2,1)
PSET (3,1),-1
PRESET (4,1),-2
LINE (1,2)-(5,2),-1
LINE (1,3)-(5,3)
LINE (10,10)-(14,14),-1,BF
LINE (20,10)-(26,16),4,B
PAINT (22,12),-1,4
CIRCLE (40,20),4,-1,,,1
PRINT POINT(1,1);POINT(2,1);POINT(3,1);POINT(4,1);POINT(3,2);POINT(3,3);POINT(12,12);POINT(22,12);POINT(44,20)
COLOR -1
PSET (1,4)
COLOR , -1
PRESET (2,4)
PRINT POINT(1,4);POINT(2,4)
VIEW SCREEN (10,30)-(20,40),-1,-1
PRINT POINT(15,35);POINT(9,35)
VIEW SCREEN (30,30)-(40,40)
PRINT POINT(35,35)
""",numbers(123,456,-1,-2,-1,123,-1,-1,-1,-1,-1,-1,-1,0),"stdout"),
    "rgb32-omitted-colors": Case("""SCREEN _NEWIMAGE(64,64,32)
COLOR 123,456
LINE (1,1)-(7,1),,BF
LINE (1,2)-(7,2),,B
LINE (1,3)-(7,3),,,65535
PSET (1,4)
LINE -(7,4),,BF
PSET (1,5)
LINE -(7,5),,B
PSET (1,6)
LINE -(7,6),,,65535
CIRCLE (24,10),3,,,,1
PRINT POINT(3,1);POINT(3,2);POINT(3,3);POINT(3,4);POINT(3,5);POINT(3,6);POINT(27,10)
PSET (12,12),66
VIEW SCREEN (10,10)-(16,16),,44
PRINT POINT(12,12);POINT(9,12)
VIEW
PSET (32,32),77
VIEW (30,30)-(36,36),,55
VIEW
PRINT POINT(32,32);POINT(29,32)
""",numbers(123,123,123,123,123,123,123,66,44,77,55),"stdout"),
    "indexed-default-colors": Case("""SCREEN 9
COLOR 3
LINE (1,1)-(4,1),-1
LINE (1,2)-(4,2)
CIRCLE (10,10),3,-1,,,1
PRINT POINT(2,1);POINT(2,2);POINT(13,10)
""",numbers(3,3,3),"stdout"),
    "circle-fill": Case('SCREEN 12\nCIRCLE (12,12), 6, 3\nPAINT (12,12), 2, 3\n'
                        'PRINT POINT(12,12);POINT(18,12);POINT(19,12)', numbers(2,3,0), "stdout"),
    "open-mode-var": Case('m$="o"\nOPEN m$,2,"out"\nPRINT #2,"ok"\nCLOSE', b"ok\n"),
    "open-input-missing": Case('ON ERROR GOTO caught\nOPEN "absent" FOR INPUT AS #1\nEND\n'
                               'caught:\nPRINT ERR\nRESUME done\ndone:\nEND',
                               numbers(53), "stdout"),
    "using-qbasic": Case((Path(__file__).resolve().parents[1] / "testcases" / "usingtest.bas")
                         .read_text(encoding="ascii"), b"""[+1.23D+05]
[-1.23D+05]
[+12.35D+04]
[-12.35D+04]
[ 12.35D+004]
[-12.35D+004]
[123.46D+003+]
[123.46D+003-]
[ $1.23D+05]
[-$1.23D+05]
[*12.35D+04]
[-12.35D+04]
[*$1.23D+05]
[-$1.23D+05]
[0.12D+06]
[-.12D+06]
[ 123,456]
[-123,456]
[123,456]
[%-123,456]
[ 123,456.1230000000]
[-123,456.1230000000]
aXb
""", "stdout"),
    "control": Case(OUT + 'PRINT #2, "ok"\nCLOSE', b"ok\n"),
    "binary-control": Case('OPEN "out" FOR BINARY AS #1\nn% = 42\nPUT #1, 1, n%\nCLOSE',
                           lambda b: b.startswith(b"*\0")),
    "binary-preserve": Case('OPEN "out" FOR BINARY ACCESS WRITE AS #1\nCLOSE #1',
                            b"keep", initial=b"keep"),
    "random-preserve": Case('OPEN "out" FOR RANDOM ACCESS WRITE AS #1\nCLOSE #1',
                            b"keep", initial=b"keep"),
    "random-put": Case('OPEN "out" FOR RANDOM AS #1 LEN = 512\nn% = 42\nPUT #1, 1, n%\nCLOSE #1',
                       lambda b: b.startswith(b"*\0")),
    "close": Case('OPEN "other" FOR OUTPUT AS #1\n' + OUT +
                  'CLOSE #1\nPRINT #2, "ok"\nCLOSE #2', b"ok\n"),
    "fields": Case(IN + OUT + 'INPUT #1, x\nINPUT #1, y\nPRINT #2, x; y\nCLOSE',
                   numbers(12, 345), data=b"12,345\n"),
    "spaces": Case(IN + OUT + 'INPUT #1, x, y\nPRINT #2, x; y\nCLOSE',
                   numbers(12, 345), data=b"12 345\n"),
    "positive": Case(IN + OUT + 'INPUT #1, n%\nPRINT #2, n%\nCLOSE', numbers(5), data=b"5\n"),
    "negative": Case(IN + OUT + 'INPUT #1, n%\nPRINT #2, n%\nCLOSE', numbers(-1), data=b"-1\n"),
    "zero": Case(IN + OUT + 'INPUT #1, n%\nPRINT #2, n%\nCLOSE', numbers(0), data=b"0\n"),
    "eof": Case(IN + OUT + 'PRINT #2, EOF(1)\nINPUT #1, x\nPRINT #2, EOF(1)\nCLOSE',
                numbers(0, -1), data=b"7\n"),
    "empty": Case(OUT + 'PRINT #2, ""\nCLOSE', b"\n"),
    "line-file": Case(IN + OUT + 'LINE INPUT #1, s$\nPRINT #2, s$\nCLOSE',
                      b"left,right\n", data=b"left,right\r\n"),
    "metadata": Case(IN + OUT + 'PRINT #2, LOF(1); FILEATTR(1,1)\nCLOSE', numbers(4, 1), data=b"test"),
    "width": Case(OUT + 'WIDTH #2, 40\nPRINT #2, "ok"\nCLOSE', b"ok\n"),
    "using-first": Case(OUT + 'PRINT #2, USING "!"; "a"\nCLOSE', b"a\n"),
    "using-literal": Case(OUT + 'PRINT #2, "prefix"\nPRINT #2, USING "!, !."; "a"; "b"\nCLOSE',
                          b"prefix\na, b.\n"),
    "erl": Case('100 ' + OUT + '110 ON ERROR GOTO 300\n200 ERROR 5\n210 END\n'
                '300 PRINT #2, ERL\n310 RESUME NEXT', numbers(200)),
    "fixed": Case(OUT + 'DIM s AS STRING * 4\ns = "abcdef"\nPRINT #2, "[";s;"]"\n'
                  's = "hi"\nPRINT #2, "[";s;"]"\nCLOSE', b"[abcd]\n[hi  ]\n"),
    "set": Case(OUT + 's$ = "abc"\nLSET s$ = "123456"\nPRINT #2, LEN(s$)\n'
                's$ = "abc"\nRSET s$ = "123456"\nPRINT #2, LEN(s$)\nCLOSE', numbers(3, 3)),
    "val": Case(OUT + 'PRINT #2, VAL("1D2"); VAL("1.2D3")\nCLOSE', numbers(100, 1200)),
    "draw-line": Case('LINE (1,1)-(6,1),2'),
    "print": Case('PRINT 1', b" 1 \n", "stdout"),
    "echo-line": Case('LINE INPUT "say words:";s$\nPRINT s$',
                      b"say words:hello all\nhello all\n", "stdout", b"hello all\n"),
    "echo-input": Case('INPUT "say words:";s$\nPRINT s$',
                       b"say words:? hello all\nhello all\n", "stdout", b"hello all\n"),
    "retry": Case('INPUT "give number";n\nPRINT n', retry, "stdout", b"moi\n 5\n"),
    "extra": Case('INPUT n\nPRINT n', lambda b: b.count(b"Redo from start") == 1
                  and b.splitlines()[-1].strip() == b"3", "stdout", b"1,2\n3\n"),
    "quotes": Case('INPUT a$, b$\nPRINT "[";a$;"][";b$;"]"',
                   lambda b: b.endswith(b"\n[][  x  ]\n"), "stdout", b'"","  x  "\n'),
    "output-replace": Case(OUT + 'PRINT #2, "x"\nCLOSE', b"x\n", initial=b"old contents"),
    "close-list": Case('OPEN "a" FOR OUTPUT AS #1\nOPEN "b" FOR OUTPUT AS #3\n'
                       + OUT + 'CLOSE #1,#3\nPRINT #2, "live"\nCLOSE', b"live\n"),
    "roundtrip": Case('OPEN "dat" FOR RANDOM AS #1 LEN = 32\nn% = 42\nPUT #1, 2, n%\n'
                      'n% = 0\nGET #1, 2, n%\n' + OUT + 'PRINT #2, n%\nCLOSE', numbers(42)),
    "seek": Case('OPEN "dat" FOR BINARY AS #1\nn% = 42\nPUT #1, 1, n%\n'
                 'n% = 0\nSEEK #1, 1\nGET #1, , n%\n' + OUT + 'PRINT #2, n%\nCLOSE', numbers(42)),
    "file-eof": Case(IN + OUT + 'PRINT #2, EOF(1); EOF(1)\nLINE INPUT #1, s$\n'
                     'PRINT #2, s$\nPRINT #2, EOF(1)\nCLOSE',
                     lambda b: b.split() == [b"0", b"0", b"last", b"-1"], data=b"last"),
    "empty-eof": Case(IN + OUT + 'PRINT #2, EOF(1); EOF(1)\nCLOSE', numbers(-1,-1)),
    "signed-limits": Case(IN + OUT + 'INPUT #1, a%, b%, c%, d%\nPRINT #2, a%; b%; c%; d%\nCLOSE',
                          numbers(-32768,32767,2,4), data=b"-32768,32767,2.5,3.5\n"),
    "overflow": Case('INPUT n%\nPRINT n%', b"? 32768\n\nRedo from start\n? -5\n-5 \n",
                     "stdout", b"32768\n-5\n"),
    "stdin-eof": Case('ON ERROR GOTO caught\nINPUT n\nEND\ncaught:\nPRINT ERR\nRESUME done\ndone:\nEND',
                         lambda b: b.count(b"Redo from start") == 1 and b.split()[-1] == b"62",
                         "stdout", b"oops\n"),
    "too-few": Case('INPUT a$, b$\nPRINT a$;b$', b"? x\n\nRedo from start\n? a,b\nab\n",
                    "stdout", b"x\na,b\n"),
    "keep": Case('LINE INPUT ; "L"; x$\nINPUT ; "I", y$\nPRINT x$; y$',
                 b"LabcIxyzabcxyz\n", "stdout", b"abc\r\nxyz\r\n"),
    "raw": Case('PRINT INPUT$(3)', b"abc\n", "stdout", b"abc"),
    "compare-empty": Case("""DIM a AS STRING
IF a = "" THEN PRINT 1
IF "" = a THEN PRINT 2
a = "a"
IF a <> "" THEN PRINT 3
IF "" <> a THEN PRINT 4
PRINT a = ""; a <> ""
""", numbers(1,2,3,4,0,-1), "stdout",
        present=("if(A_s.empty())", "if(!A_s.empty())"),
        absent=('std::string_view(A_s)', 'std::string_view("")')),
    "compare-left": Case("""DIM a AS STRING, b AS STRING
a = "abcd"
b = "abc"
PRINT LEFT$(LEFT$(a,3),2) = "ab"; "ab" <= LEFT$(a,2)
PRINT LEFT$(a,3) = b; b >= LEFT$(a,2); LEFT$(a,3) < LEFT$(b,2)
PRINT a > b; b < a; LEFT$(a,0) = ""; "" = LEFT$(b,0)
""", numbers(-1,-1,-1,-1,0,-1,-1,-1,-1), "stdout",
        present=('A_s.compare(0, 2, "ab", 2)', 'A_s.compare(0, 2, B_s) <= 0',
                 'A_s.compare(0, 3, B_s, 0, 2)', 'A_s.compare(B_s)'),
        absent=("B_FuncLEFT_S",)),
    "compare-views": Case("""DIM a AS STRING, b AS STRING * 4, n AS INTEGER
a = "a" + CHR$(0) + "bc"
b = a
n = 2
PRINT a = "a"; "a" + CHR$(0) + "bc" = b; b = "a" + CHR$(0) + "bd"
PRINT LEFT$(a,n) = LEFT$(b,2); MID$(b,8) = ""; RIGHT$(a,2) = MID$(b,3)
PRINT LEFT$(MID$(a,2),1) = CHR$(0); b <> ""
ON ERROR GOTO caught
IF LEFT$(a,-1) = "" THEN PRINT 99
END
caught:
PRINT ERR
RESUME done
done:
END
""", numbers(0,-1,0,-1,-1,-1,-1,-1,5), "stdout",
        present=("B_FuncLEFT_S", "B_FuncMID_S")),
    "concat-flat": Case("""DIM a AS STRING
a = "abcd"
a = LEFT$(a,1) + "koe" + RIGHT$(a,1)
PRINT a
""", b"akoed\n", "stdout", present=("A_s = B_Concat(",),
        absent=("std::move(A_s)",), counts=(("B_Concat(", 2),)),  # definition and call
    "concat-branches": Case("""DIM a AS STRING, b AS STRING, f AS STRING * 3
a = "ab"
b = "xy"
f = "Q"
PRINT (a + b) + (f + (a + CHR$(0) + RIGHT$(b,1))) + a
PRINT a; b; f
""", b"abxyQ  ab\0yab\nabxyQ  \n", "stdout",
        absent=("std::move(A_s)", "std::move(B_s)"), counts=(("B_Concat(", 2),)),
    "concat-prepend": Case('DIM a AS STRING\na = "yz"\na = "x" + a\nPRINT a\na = a + "!"\nPRINT a',
                           b"xyz\nxyz!\n", "stdout",
                           present=('B_Concat("x", std::move(A_s))', 'A_s += "!";')),
    "concat-call": Case("""DECLARE FUNCTION suffix$ ()
DIM SHARED a AS STRING
a = STRING$(80, "x")
PRINT suffix$ + LEFT$(a,1) + "!"
FUNCTION suffix$
  a = STRING$(200, "x")
  suffix$ = "a"
END FUNCTION
""", b"ax!\n", "stdout", present=("B_Concat(SUFFIX_f(), std::string(",), counts=(("B_Concat(", 2),)),
    "concat-reuse": Case("""DIM a AS STRING, b AS STRING
a = STRING$(80, "x")
b = "yz"
a = "[" + a + "]"
PRINT a
a = a + b + LEFT$(a,3)
PRINT a
a = b + a + a
PRINT a
a = b + (a + "!")
PRINT a
PRINT b
""", concat_reuse_output, "stdout",
        present=('B_Concat("[", std::move(A_s), "]")',),
        absent=("std::move(B_s)",)),
    "numeric-constraints": Case("""DIM n AS INTEGER, u AS _UNSIGNED INTEGER, x AS DOUBLE
n = -15
u = 15
x = 14.6
PRINT SGN(n); SGN(u); SGN(x); SGN(n + 15)
PRINT HEX$(u); " "; OCT$(u); " "; _BIN$(u)
PRINT HEX$(x); " "; OCT$(x); " "; _BIN$(x)
""", lambda b: b.split() == b"-1 1 1 0 F 17 1111 F 17 1111".split(), "stdout",
        absent=("enable_if",)),
    "snippets-minimal": Case('END', absent=("B_FixedString", "B_FixedReference", "B_Concat",
                                           "GosubStack", "B_EventJump", "B_Return_Dispatch")),
    "snippets-strings": Case('DIM a AS STRING, b AS STRING\na = "a"\nb = "b"\nPRINT a+b',
                             b"ab\n", "stdout", absent=("B_Concat", "B_FixedString")),
    "snippets-io": Case('DIM s AS STRING\nINPUT s\nOPEN "out" FOR OUTPUT AS #1\n'
                        'PRINT #1, MID$(s,2)\nCLOSE',
                        present=("B_FuncMID_S",),
                        absent=("B_FixedString", "B_FixedReference", "B_Concat", "B_FuncLEFT_S",
                                "B_FuncRIGHT_S", "GosubStack", "B_EventJump")),
    "snippets-inline": Case('DIM s AS STRING * 4\ns="abcd"\nPRINT LEN(s); ASC(MID$(s,2,1))',
                            numbers(4,98), "stdout", present=("B_FixedString", "B_ASC_MID"),
                            absent=("B_FuncMID_S", "B_FuncASC", "B_FuncLEN", "B_FixedReference", "B_Concat")),
    "fixed-random": Case("""DIM a AS STRING * 4, b AS STRING
OPEN "dat" FOR RANDOM AS #1 LEN = 6
FIELD #1, 4 AS a, 2 AS b
LSET a = "cat"
RSET b = "X"
PUT #1, 1
a = ""
b = ""
GET #1, 1
PRINT "["; a; b; "]"
CLOSE
""", b"[cat  X]\n", "stdout", absent=("void* target, std::size_t bytes",
                                  "const void* source, std::size_t bytes")),
    "fixed-varptr": Case("""DIM s AS STRING * 2, ptr AS STRING
SCREEN 13
s = "R1"
ptr = VARPTR$(s)
s = "D2"
DRAW "BM10,10C15X" + ptr
PRINT POINT(10,12)
""", numbers(15), "stdout"),
    "fixed-range": Case("""DIM a AS STRING * 3, lo AS STRING * 2, hi AS STRING * 4
a = "cat"
lo = "ab"
hi = "dog"
SELECT CASE a
CASE lo TO hi: PRINT 1
CASE ELSE: PRINT 0
END SELECT
SELECT CASE MID$(a,2)
CASE RIGHT$(a,2): PRINT 2
END SELECT
""", numbers(1,2), "stdout"),
    "fixed-redim": Case('REDIM s(1) AS STRING * 3\ns(0)="xyz"\n'
                        'ERASE s\nREDIM s(2) AS STRING * 3\ns(2)="A"\n'
                        'PRINT "[";s(0);s(2);"]"', b"[   A  ]\n", "stdout"),
    "fixed-embedded": Case('DIM s AS STRING * 5\ns="a"+CHR$(0)+"b"\n'
                           'OPEN "out" FOR BINARY AS #1\nPUT #1, 1, s\nCLOSE',
                           b"a\0b  "),
    "fixed-overlap": Case("""DIM s AS STRING * 6
s = "abcdef"
MID$(s, 2, 4) = LEFT$(s, 4)
PRINT s
MID$(s, 1) = MID$(s, 3)
PRINT s
s = MID$(s, 2, 3)
PRINT "["; s; "]"
RSET s = LEFT$(s, 3)
PRINT "["; s; "]"
LSET s = RIGHT$(s, 3)
ASC(s, 2) = 90
PRINT "["; s; "]"
""", b"aabcdf\nbcdfdf\n[cdf   ]\n[   cdf]\n[cZf   ]\n", "stdout"),
    "fixed-views": Case("""DIM a AS STRING * 4, b AS STRING * 3
a = "ab"
b = "XYZ!"
PRINT MID$(a,1,1) + MID$(b,2,1)
PRINT "[" + a + b + "]"
PRINT b + LEFT$(a,2); RIGHT$(b,2) + a
PRINT UCASE$(a); LCASE$(RIGHT$(b,2))
PRINT MID$(a + b, 4, 3)
WRITE a, RTRIM$(a)
PRINT USING "&"; b
""", b'aY\n[ab  XYZ]\nXYZabYZab  \nAB  yz\n XY\n"ab  ","ab"\nXYZ\n', "stdout"),
    "fixed-compare": Case("""DIM a AS STRING * 3, b AS STRING * 4
a = "ab"
b = a
PRINT a = "ab "; a = "ab"; a < b; a = LEFT$(b,3)
PRINT LEN(b); LEN(RTRIM$(b)); LEN(LTRIM$(RIGHT$(b,2)))
SELECT CASE a
CASE "ab ": PRINT 1
CASE ELSE: PRINT 2
END SELECT
""", numbers(-1,0,-1,-1,4,2,0,1), "stdout"),
    "fixed-bin": Case("""DIM s AS STRING * 5, t AS STRING * 5
s = "A" + CHR$(0) + "BCD"
OPEN "out" FOR BINARY AS #1
PUT #1, 1, s
GET #1, 1, t
CLOSE
PRINT LEN(t); ASC(MID$(t,2,1)); t = s; t = "A"; t = "A" + CHR$(0) + "BCD"
""", numbers(5,0,-1,0,-1), "stdout", absent=("field.write(", "field.read(")),
    "fixed-file-input": Case(IN + 'DIM a AS STRING * 4, b AS STRING * 3\n'
                             'INPUT #1, a, b\nPRINT "[";a;"][";b;"]"\n'
                             'LINE INPUT #1, a\nPRINT "[";a;"]"\nCLOSE',
                             b"[a,b ][xyz]\n[hi  ]\n","stdout",b'"a,b",xyzabc\nhi\n'),
    "fixed-fields": Case("""TYPE item
  txt AS STRING * 3
  tail AS STRING * 2
END TYPE
DIM v(1) AS item
v(0).txt = "abcde"
v(0).tail = RIGHT$(v(0).txt,1)
v(1) = v(0)
v(0).txt = "Z"
PRINT "["; v(1).txt; v(1).tail; v(0).txt; "]"
""", b"[abcc Z  ]\n", "stdout"),
    "fixed-typed-ref": Case("""DECLARE SUB change(x AS STRING * 4)
DIM s AS STRING * 4
s = "ab"
CALL change(s)
PRINT "[";s;"]"
SUB change(x AS STRING * 4)
  x = RIGHT$(x,3)
END SUB
""", b"[b   ]\n", "stdout", present=("B_FixedString",), absent=("B_FixedReference",)),
    "fixed-ref-pad": Case("""DECLARE SUB change (x AS STRING)
DECLARE SUB show (x AS STRING)
DIM s(1) AS STRING * 4
s(1) = "abcd"
CALL show(s(1))
CALL change(s(1))
CALL show(s(1))
CALL change(LEFT$(s(1),2))
CALL show(s(1))
SUB change(x AS STRING)
  x = RIGHT$(x,2)
END SUB
SUB show(x AS STRING)
  PRINT "[";x;"]"
END SUB
""", b"[abcd]\n[cd  ]\n[cd  ]\n", "stdout"),
    "fixed-clear": Case('DIM a AS STRING * 3, b AS STRING * 3\na="ab"\nb="c"\n'
                        'SWAP a,b\nPRINT "[";a;b;"]"\nCLEAR\nPRINT "[";a;b;"]"',
                        b"[c  ab ]\n[      ]\n", "stdout",
                        absent=("struct FileDescriptor", "class Player", "std::vector<void*> GosubStack",
                                "#include <SDL", "B_EventJump", "B_FixedReference")),
    "fixed-slice-bounds": Case('DIM s AS STRING * 3\ns="abc"\n'
                               'PRINT LEN(MID$(s,4)); LEN(LEFT$(s,0)); LEN(RIGHT$(s,10))\n'
                               'ON ERROR GOTO caught\nMID$(s,4,1)="X"\nEND\n'
                               'caught:\nPRINT ERR\nRESUME done\ndone:\nEND',
                               numbers(0,0,3,5),"stdout"),
    "fixed-ref": Case('DECLARE SUB change (x AS STRING)\nDIM s AS STRING * 4\n'
                      'CALL change(s)\nPRINT "[";s;"]"\nSUB change (x AS STRING)\n'
                      'x = "abcdef"\nEND SUB', b"[abcd]\n", "stdout"),
    "fixed-input": Case('DIM s AS STRING * 4\nLINE INPUT s\nPRINT "[";s;"]"',
                        b"abcde\n[abcd]\n","stdout",b"abcde\n"),
    "fixed-default": Case('DIM s AS STRING * 4\nPRINT "[";s;"]"\ns = "hi"\ns = s + "abc"\n'
                          'PRINT "[";s;"]"', b"[    ]\n[hi  ]\n","stdout"),
    "fixed-array": Case('DIM s(1) AS STRING * 3\ns(0)="abcde"\nPRINT s(0);s(1)',
                        b"abc   \n","stdout"),
    "val-more": Case('PRINT VAL(""); VAL("1d-2"); VAL("&HD"); VAL("&HFFFFFFFF")',
                     numbers(0,0.01,13,-1),"stdout"),
    "redim-param": Case('SUB test(a() AS INTEGER)\nREDIM a(3) AS INTEGER\nEND SUB',
                        diagnostic=b"REDIM of a parameter array"),
    "pixels": Case('SCREEN 13\nLINE (1,-1)-(5,-1),4\nLINE (-2,1)-(7,1),2\n'
                   'LINE (3,5)-(3,0),3\nLINE (7,7)-(7,7),6\nLINE (0,10)-(5,15),8\n'
                   'PRINT POINT(0,1);POINT(3,1);POINT(7,7);POINT(2,0);POINT(3,13)',
                   numbers(2,3,6,0,8),"stdout"),
    "box": Case('SCREEN 12\nLINE (-2,-2)-(6,6),4,BF\nLINE (2,2)-(5,5),3,B\n'
                'PRINT POINT(0,0);POINT(3,2);POINT(4,4);POINT(7,7)', numbers(4,3,4,0),"stdout"),
    "freefile": Case('OPEN "a" FOR OUTPUT AS #1\nOPEN "b" FOR OUTPUT AS #3\n'
                     'PRINT FREEFILE\nCLOSE', numbers(2), "stdout"),
    "retry-atomic": Case('a=41\nb=42\nON ERROR GOTO caught\nINPUT a,b\nEND\ncaught:\n'
                         'PRINT a;b\nRESUME done\ndone:\nEND',
                         lambda b: b.count(b"Redo from start") == 1 and b.split()[-2:] == [b"41",b"42"],
                         "stdout",b"9,bad\n"),
    "file-quoted": Case(IN + OUT + 'INPUT #1, a$, b$, c$\nPRINT #2, "[";a$;"][";b$;"][";c$;"]"\nCLOSE',
                        b"[][ x ][a,b]\n", data=b'""," x ","a,b"\n'),
    "short-get": Case('ON ERROR GOTO caught\nOPEN "in" FOR BINARY AS #1\nGET #1, 1, n%\n'
                      'END\ncaught:\nPRINT ERR\nRESUME done\ndone:\nCLOSE',
                      numbers(62), "stdout", b"a"),
    "erl-implicit": Case('100 ON ERROR GOTO 300\n175 x=1\nERROR 5\nEND\n'
                         '300 PRINT ERL\nRESUME done\ndone:\nEND',numbers(175),"stdout"),
    "fixed-read": Case('DIM s AS STRING * 4\nDATA "abcdef"\nREAD s\nPRINT s', b"abcd\n","stdout"),
    "file-final": Case(IN + OUT + 'INPUT #1, x\nPRINT #2, x;EOF(1)\nCLOSE',
                       numbers(123,-1), data=b"123"),
    "inkey": Case('SLEEP 1\nPRINT INKEY$;INPUT$(2)', b"abc\n","stdout",b"abc"),
    "mixed-input": Case('PRINT INPUT$(2)\nLINE INPUT s$\nPRINT s$',
                        b"ab\ncde\ncde\n", "stdout", b"abcde"),
    "screen-input": Case('SCREEN 13\nINPUT n%\nPRINT n%', b"? 42\n 42 \n","stdout",b"42\n"),
    "screen-modes": Case('\n'.join('SCREEN %d\nPSET (1,1)\nPRINT POINT(1,1)' % m
                                   for m in (1,2,3,4,7,8,9,10,11,12,13)),
                         numbers(3,1,1,1,15,15,15,1,1,15,15),"stdout"),
    "short-input": Case('ON ERROR GOTO caught\n' + IN + 's$=INPUT$(3,#1)\nEND\n'
                        'caught:\nPRINT ERR\nRESUME done\ndone:\nCLOSE',
                        numbers(62),"stdout",b"ab"),
    "varptr-play-draw": Case("""ON ERROR GOTO caught
SCREEN 13
n%=3
s$="D2"
a$=VARPTR$(n%)
b$=VARPTR$(s$)
DRAW "BM10,10C15R=" + a$ + "X" + b$ + "L1"
PRINT POINT(12,12)
DRAW "BR=" + a$
DRAW "X" + b$
PRINT POINT(15,14)
n%=64
s$="P64"
PLAY "MFT255P=" + a$ + "X" + b$ + "P64"
PLAY "P=" + a$
PLAY "X" + b$
inner$="P64"
s$="X"+VARPTR$(inner$)+"P64"
PLAY "X"+b$+"P64"
inner$=STRING$(200,32)+"P64"
PLAY "X"+b$+"P64"
FOR i%=0 TO LEN(a$)-1
PLAY "P=" + LEFT$(a$,i%)
PLAY "X" + LEFT$(b$,i%)
DRAW "R=" + LEFT$(a$,i%)
DRAW "X" + LEFT$(b$,i%)
NEXT
PLAY "X" + a$
PLAY "P=" + b$
DRAW "R=" + b$
DRAW "X" + a$
PLAY "X" + CHR$(3) + STRING$(LEN(b$)-1,0)
DRAW "R=" + CHR$(2) + STRING$(LEN(a$)-1,1)
PLAY "P=" + CHR$(4) + MID$(a$,2)
PRINT errors%=LEN(a$)*4+7
END
caught:
IF ERR <> 5 THEN PRINT "bad"; ERR: END
errors%=errors%+1
RESUME NEXT
""", numbers(15,15,-1), "stdout"),
    "clipped-style": Case('SCREEN 13\nLINE (0,0)-(4,0),4,,&HAAAA\n'
                          'PRINT POINT(0,0);POINT(1,0);POINT(2,0)',numbers(4,0,4),"stdout"),
    "nested-user-types": Case(
        'TYPE zinner\n'
        ' c AS DOUBLE\n'
        'END TYPE\n'
        'TYPE ymiddle\n'
        ' inner AS zinner\n'
        'END TYPE\n'
        'TYPE outer\n'
        ' middle AS ymiddle\n'
        ' other AS zinner\n'
        ' b AS STRING\n'
        'END TYPE\n'
        'TYPE aouter\n'
        ' subtest AS zinner\n'
        'END TYPE\n'
        'DIM x AS outer, y AS outer\n'
        'DIM z AS aouter\n'
        'DIM items(2) AS outer\n'
        'y.middle.inner.c = 4.5\n'
        'y.other.c = 2\n'
        'y.b = "hello"\n'
        'x = y\n'
        'items(1) = x\n'
        'z.subtest.c = 7\n'
        'PRINT x.middle.inner.c; items(1).other.c; x.b; z.subtest.c\n',
        b" 4.5  2 hello 7 \n", "stdout"),
    "nested-types-fixture": Case(
        (Path(__file__).resolve().parents[1] / "testcases/typenstest.bas").read_text()),
}


def limit_run():
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    soft, hard = resource.getrlimit(resource.RLIMIT_FSIZE)
    maximum = 32 * 1024 * 1024
    if soft == resource.RLIM_INFINITY or soft > maximum:
        resource.setrlimit(resource.RLIMIT_FSIZE, (maximum, hard))


def run(qbc, name):
    case = CASES[name]
    with tempfile.TemporaryDirectory(prefix="qbc-" + name + "-") as tmp:
        root = Path(tmp)
        (root / "case.bas").write_text(case.source + "\n", encoding="ascii")
        (root / "in").write_bytes(case.data)
        if case.initial:
            (root / "out").write_bytes(case.initial)
        env = dict(os.environ, TMPDIR=tmp)
        env.setdefault("SDL_VIDEODRIVER", "dummy")
        env.setdefault("SDL_AUDIODRIVER", "dummy")
        try:
            if case.present or case.absent or case.counts:
                cpp = subprocess.run([qbc, "-EE", "case.bas"], cwd=root, env=env,
                                     capture_output=True, timeout=60, text=True)
                if cpp.returncode:
                    return "BUILD", cpp.stderr[:190]
                for snippet in case.present:
                    if snippet not in cpp.stdout:
                        return "DIFF", f"missing {snippet} in generated C++"
                for snippet in case.absent:
                    if snippet in cpp.stdout:
                        return "DIFF", f"unexpected {snippet} in generated C++"
                for snippet, expected in case.counts:
                    actual = cpp.stdout.count(snippet)
                    if actual != expected:
                        return "DIFF", f"expected {expected} occurrences of {snippet}, got {actual}"
            build = subprocess.run([qbc, "case.bas", "-o", "prog"], cwd=root, env=env,
                                   capture_output=True, timeout=60)
            if case.diagnostic:
                if build.returncode == 255 and case.diagnostic in build.stderr and b"case.bas:2:" in build.stderr:
                    return "PASS", "diagnostic"
                return "DIFF", "missing source diagnostic"
            if build.returncode:
                lines = build.stderr.decode(errors="replace").splitlines()
                msg = next((x for x in lines if "error:" in x.lower()), (lines or [""])[-1])
                return "BUILD", msg[:190]
            if case.warnings is not None:
                # A deferred diagnostic (e.g. OPEN) can arrive out of line order.
                actual = sorted((int(n), msg) for n, msg in re.findall(
                    r"case\.bas:(\d+):\d+: Warning: (.*)", build.stderr.decode(errors="replace")))
                if len(actual) != len(case.warnings) or any(
                        n != line or not msg.startswith(prefix)
                        for (n, msg), (line, prefix) in zip(actual, sorted(case.warnings))):
                    return "DIFF", f"unexpected source warnings {actual!r}"
            if case.expected is None:
                return "PASS", "compile only"
            with (root / "in").open("rb") as inp, (root / "stdout").open("wb") as out:
                p = subprocess.run(["./prog"], cwd=root, env=env, stdin=inp, stdout=out,
                                   stderr=subprocess.PIPE, timeout=3)
            if p.returncode:
                msg = p.stderr.decode(errors="replace").splitlines()
                return "RUN", str(p.returncode) + " " + (msg or [""])[0][:150]
            if name=="device-path" and (root/"scrn:").exists():
                return "DIFF", "created a literal device file"
            actual = (root / case.output).read_bytes()
            if "bin" not in name and name != "random-put":
                actual = actual.replace(b"\r\n", b"\n")
            try:
                ok = case.expected(actual) if callable(case.expected) else actual == case.expected
            except (ValueError, IndexError):
                ok = False
            return ("PASS", "") if ok else ("DIFF", repr(actual[:150]))
        except (OSError, subprocess.TimeoutExpired) as e:
            return "ERROR", str(e)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("qbc", nargs="?", default="./qbc")
    parser.add_argument("names", nargs="*")
    parser.add_argument("--list", action="store_true")
    parser.add_argument("-j", type=int, default=1)
    args = parser.parse_args()
    if args.list:
        print(*CASES, sep="\n")
        return 0
    qbc = Path(args.qbc).resolve()
    if not qbc.is_file() or not os.access(qbc, os.X_OK):
        parser.error("Pass a path to the built qbc executable")
    names = args.names or list(CASES)
    if args.j < 1 or any(n not in CASES for n in names):
        parser.error("Use a positive job count and test names from --list")
    limit_run()
    passed = 0
    with ThreadPoolExecutor(max_workers=args.j) as pool:
        for name, (status, msg) in zip(names, pool.map(lambda n: run(qbc, n), names)):
            print(f"{status:5} {name:18} {msg}", flush=True)
            passed += status == "PASS"
    print(f"{passed}/{len(names)} passed")
    return int(passed != len(names))


if __name__ == "__main__":
    raise SystemExit(main())
