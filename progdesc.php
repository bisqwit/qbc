<?php
//TITLE=QuickBasic compiler clone (incomplete)

$title = 'QuickBasic compiler clone';
$progname = 'qbc';
$git = 'git://bisqwit.iki.fi/qbc.git';

function usagetext($prog)
{
  exec($prog.' --help', $kk);
  $k='';foreach($kk as $s)$k.="$s\n";
  return $k;
}

$text = array(
   '1. Purpose' => "

<b>This is a DEVELOPMENT PROJECT. It is NOT A FINISHED PRODUCT.</b>
 <p>
Purpose is to provide tools for running QuickBASIC programs in
Linux and other non-MS-DOS -environments.
 <p>
It currently seems like it will become a QuickBASIC to C++
translator. In fact, it already translates a large subset
of QuickBASIC to C++. However, the resulting code is not
maintainable, and the library which it requires, is not
finished. But it is being developed, in hopes it will
one day enable running complicated DOS-specific QuickBASIC programs
such as <a href=\"http://bisqwit.iki.fi/src/nesmpaku.bas\">this</a>,
under Linux.
 <p>
UPDATE 2008-01-27: First significant milestone: It actually compiles
the BAS file linked above and runs it successfully (with only a few
visual glitches)! Microsoft Nibbles also runs, with similar constraints.

<!--
Several ideas are, what this should become.
<ul>
 <li>Interpreter<blockquote>
        Pros:
        <ul>
         <li>Portable</li>
        </ul>
        Cons:
        <ul>
         <li>No standalone programs</li>
        </ul>
  </blockquote></li>
 <li>Compiler / translator, for:
     <ul>
      <li>Assembler<blockquote>
           Pros:
            <ul>
             <li>Should be fast</li>
            </ul>
           Cons:
            <ul>
             <li>Restricted to a certain architecture</li>
            </ul>
       </blockquote></li>
      <li>To C++ (CURRENT CHOICE)<blockquote>
           Pros:
            <ul>
             <li>Should become fast</li>
             <li>Multi-architecture</li>
            </ul>
           Cons:
            <ul>
             <li>Most certainly unmaintainable</li>
             <li>Requires a C++ compiler</li>
            </ul>
       </blockquote></li>
      <li>To Ruby<blockquote>
           Pros:
            <ul>
             <li>Should be elegant and maintainable</li>
             <li>Multi-architecture</li>
            </ul>
           Cons:
            <ul>
             <li>Ruby isn't yet very well-spread</li>
             <li>Certainly not so fast</li>
            </ul>
       </blockquote></li>
     </ul>
  </li>
</ul>
-->

", '1.1. Project status' => "

<ul>
 <li>Compiler is almost finished.</li>
 <li>Runtime library implementation is being developed; simple programs already run.</li>
</ul>

", '1.1. Feature list' => "

<style type=\"text/css\"><!--
 .features { border-collapse: collapse; width: default }
 .features tr td { border: 1px solid #000 }
 .features tr th { border: 1px solid #000 }
 .features tr td { text-align: left; horizontal-align: left; vertical-align: top }
 .features tr th { text-align: left; horizontal-align: left; vertical-align: top }
 .hdrf { width:10% }
 .hdrs { width:10% }
 .hdrc { width:60% }
--></style>

<table class=features>
 <tr><th class=hdrf>Feature</th> <th class=hdrs>Status</th> <th class=hdrc>Comments</th>
 <tr><th>Numeric labels</th> <td>Ok</td> <td>Not reflected in ERL yet</td>
 <tr><th>Symbolic labels</th> <td>Ok</td>
 <tr><th>INTEGER type <td>Ok <td>Signed 16-bit integer datatype. Suffix: %
 <tr><th>LONG type <td>Ok <td>Signed 32-bit integer datatype. Suffix: &
 <tr><th>STRING type <td>Ok</td> <td>Also allowed in user types. Suffix: \$
 <tr><th>SINGLE type <td>Ok <td>Suffix: !
 <tr><th>DOUBLE type <td>Ok <td>Suffix: #
 <tr><th>_FLOAT type <td>Ok <td>QB64 extension. Suffix: ##
 <tr><th>_BYTE type <td>Ok</td> <td>QB64 extension. Signed 8-bit integer datatype. Suffix: %%
 <tr><th>_UNSIGNED _BYTE type <td>Ok</td> <td>QB64 extension. Unsigned 8-bit integer datatype. Suffix: ~%%
 <tr><th>_UNSIGNED INTEGER type <td>Ok</td> <td>QB64 extension. Unsigned 16-bit integer datatype. Suffix: ~%
 <tr><th>_UNSIGNED LONG type <td>Ok</td> <td>QB64 extension. Unsigned 32-bit integer datatype. Suffix: ~&
 <tr><th>_OFFSET type <td>Ok</td> <td>QB64 extension. Signed integer datatype equivalent to std::ssize_t. Suffix: %&
 <tr><th>_UNSIGNED _OFFSET type <td>Ok</td> <td>QB64 extension. Unsigned integer datatype equivalent to std::size_t. Suffix: ~%&
 <tr><th>_BIT*n type <td>Buggy <td>QB64 extension; parsed, not implemented . Suffix: `n
 <tr><th>_UNSIGNED _BIT*n type <td>Buggy <td>QB64 extension; parsed, not implemented. Suffix: ~`n
 <tr><th>STRING*n type <td>Buggy <td>Length constraint is ignored. Suffix: \$n
 <tr><th>TYPE ... END TYPE <td>Ok
 <tr><th>Variable type suffixes <td>Ok <td>As indicated above
 <tr><th>Implicit scalar variables <td>Ok <td>Warning is given when a variable is declared implicitly
 <tr><th>Implicit array variables <td>Ok <td>Warning is given when a variable is declared implicitly
 <tr><th>SELECT CASE <td>Ok
 <tr><th>CASE expr <td>Ok <td>Same as CASE IS = expr
 <tr><th>CASE IS expr <td>Ok <td>Same as CASE IS = expr
 <tr><th>CASE IS operator expr <td>Ok <td>Accepted operators: &lt;, &lt;=, =, >=, >, <>, NOT and mispellings: =&lt;, =>, >&lt;
 <tr><th>CASE expr TO expr <td>Ok <td>When all the CASE expressions are integer constants and the TO range spans more than 512 values, the compiled code requires GCC, ICC or Clang++ to build.
 <tr><th>CASE expr, expr, ... <td>Ok
 <tr><th>SELECT CASE with constant integer values <td>Ok <td>Translated into switch{} in C++, as long as there are no CASE IS options with an operator other than =
 <tr><th>SELECT CASE with constant string values <td>Ok <td>Translated into switch{} in C++ with a hashmap, as long as there are no CASE IS options with an operator other than =, or ranged cases
 <tr><th>SELECT CASE with non-constant values, or with comparator operands, or with float values <td>Ok <td>Translated into a series of if(). CASE expressions are only evaluated once.
 <tr><th>SELECT CASE with a non-constant expression <td>Ok <td>The select-expression is evaluated only once
 <tr><th>ON ... GOTO/GOSUB <td>Ok <td>Translated into a very optimal SELECT CASE internally. If you are aiming for QuickBASIC compatibility, ON..GOTO is preferred over SELECT CASE, because QuickBASIC optimizes the former but not the latter. In QBC, either is fine. (In QB64, neither is fine. Nothing is fine.)
 <tr><th>WHILE ... WEND <td>Ok <td>Same as DO WHILE ... LOOP, except does not provide a scope for \"EXIT DO\". WEND and LOOP cannot be interchanged.
 <tr><th>DO ... LOOP <td>Ok
 <tr><th>DO WHILE ... LOOP <td>Ok
 <tr><th>DO UNTIL ... LOOP <td>Ok <td>Interpreted as DO WHILE NOT ... LOOP
 <tr><th>DO ... LOOP WHILE <td>Ok
 <tr><th>DO ... LOOP UNTIL <td>Ok <td>Interpreted as DO ... LOOP WHILE NOT
 <tr><th>DO WHILE/UNTIL ... LOOP WHILE/UNTIL <td>Disputable <td>Having two exit conditions is illegal in QuickBASIC. QBC produces a warning message, but accepts it anyway. In many situations where QBC produces a warning/error message, it still tries to do what makes most sense.
 <tr><th>FOR ... NEXT <td>Ok
 <tr><th>Non-constant end-values in FOR ... NEXT <td>Ok <td>End-value is evaluated only once
 <tr><th>Non-constant steps in FOR ... NEXT <td>Ok <td>Step is evaluated only once
 <tr><th>NEXT a,b,c <td>Ok <td>Shortcut syntax (same as NEXT a: NEXT b: NEXT c)
 <tr><th>NEXT <td>Ok <td>Shortcut syntax (loop variable name can be omitted)
 <tr><th>IF... THEN... ELSEIF... ELSE... ENDIF (multi-line) <td>Ok
 <tr><th>IF... THEN... ELSE...  (single-line) <td>Ok
 <tr><th>IF... GOTO...  <td>Ok <td>Shortcut syntax (THEN can be omitted when immediately followed by GOTO)
 <tr><th>IF... THEN numeric-label ELSE numeric-label <td>Ok <td>Shortcut syntax (GOTO can be omitted when between THEN/ELSE and a numeric label)
 <tr><th>IF... THEN REM comment <td>Ok <td>This is a single-line IF.
 <tr><th>IF... THEN 'comment <td>Ok <td>This is a multi-line IF.
 <tr><th>SUB ... END SUB <td>Ok
 <tr><th>FUNCTION ... END FUNCTION <td>Ok
 <tr><th>DEF FN ... END DEF <td>Ok <td>END SUB, END FUNCTION and END DEF are interchangeable just like in QuickBASIC IDE. (They are not interchangeable in QuickBASIC's commandline compiler, though.)
 <tr><th>DECLARE FUNCTION <td>Ok <td>Mandatory only when the FUNCTION is used before definition. (To disambiguate from implicit array access.)
 <tr><th>DECLARE SUB <td>Ok <td>Semi-mandatory when the SUB is used before definition. The compiler makes a guess of the prototype based on first use, but it may be wrong.
 <tr><th>BYVAL parameters <td>Ok <td>Arrays cannot be passed \"BYVAL\" though.
 <tr><th>SEG parameters <td>Partial <td>SEG attribute is ignored
 <tr><th>Other parameters <td>Ok <td>Automatically converted into BYVAL if can be done without changing program semantics. Non-numeric parameters (STRING and usertypes) are passed by const-reference when <i>automatic</i> BYVAL is inserted, by copy when explicit BYVAL is used and by reference otherwise.
 <tr><th>ANY parameters <td>Ok <td>Array element type will be deduced from either the first call or the definition, and fixed at that point
 <tr><th>\$STATIC arrays into array parameters <td>Ok <td>Number of dimensions deduced at call-time, can vary from call to call
 <tr><th>\$DYNAMIC arrays into array parameters <td>Ok <td>Number of dimensions deduced at call-time, can vary from call to call
 <tr><th>STATIC statement <td>Ok <td>Accepts explicit array bounds, even though QuickBASIC does not.
 <tr><th>SHARED statement <td>Ok <td>Accepts explicit array bounds, even though QuickBASIC does not. If the SHARED variable does not exist, creates one.
 <tr><th>STATIC clause <td>Ok <td>Attached to SUB/FUNCTION/DEF declaration
 <tr><th>SHARED clause <td>Ok <td>Attached to DIM/REDIM
 <tr><th>DIM, REDIM statements, COMMON <td>Ok <td>REDIM cannot be used for parameter arrays. REDIM does not erase array contents, but may change their order.
 <tr><th>COMMON statement <td>Partial <td>Interpreted as DIM
 <tr><th>DEF FNxx(...) = ...<td>Ok <td>All variables from the main program are visible to DEF functions as if they were SHARED variables, regardless of whether you use the single-line or multi-line DEF syntax. They are a bit like closures in modern languages.
 <tr><th>Redefining FNxx <td>Unsupported <td>GW-BASIC allows redefining FNxx functions at runtime. (<a href=\"http://bisqwit.iki.fi/jutut/kuvat/programming_examples/gwbasictetris.bas\">Example program</a>.) While this would technically be doable, it is hard to optimize. QuickBASIC does not support this either.
 <tr><th>CONST <td>Ok <td>Anything is accepted as long as the expression can be evaluated at compile time. (User functions are not accepted in CONSTs.)
 <tr><th>LET <td>Ok <td>There are no situations where the LET keyword is mandatory. It can however speed up compilation when dealing with implicitly declared arrays.
 <tr><th>Sub calls (implicit) <td>Ok
 <tr><th>CALL (explicit sub call) <td>Ok <td>CALL is mandatory when calling a SUB without parameters in the beginning of a line containing multiple statements. It can otherwise speed up compilation in some cases, when the compiler does not need to waste time differentiating between array access and subfunction call syntax.
 <tr><th>OPTION BASE <td>Ok
 <tr><th>\$DYNAMIC, \$STATIC <td>Ok <td>Only valid in the beginning of comments (either REM or ')
 <tr><th>\$INCLUDE: '...' <td>Ok <td>Only valid in the beginning of comments (either REM or ')
 <tr><th>DATA, RESTORE, READ <td>Ok
 <tr><th>ERASE <td>Ok
 <tr><th>OPEN ... AS <td>Ok
 <tr><th>OPEN ... , (old syntax) <td>Ok <td>If mode string is compile-time constant, will be translated into new-style OPEN (more efficient code)
 <tr><th>RANDOM/OUTPUT/INPUT/APPEND/BINARY (OPEN modes)<td>Ok
 <tr><th>ACCESS READ/WRITE/READ WRITE (OPEN modes)<td>Ok
 <tr><th>SHARED/LOCK READ/LOCK WRITE/LOCK READ WRITE (OPEN modes)<td>Ok
 <tr><th>PRINT/PRINT #/LPRINT <td>Partial <td>LPRINT does not work
 <tr><th>? <td>Ok <td>Shortcut syntax (? is interpreted as PRINT)
 <tr><th>USING (PRINT attribute) <td>Buggy <td>Comma and period are interpreted even when should not, otherwise ok
 <tr><th>SPC, TAB (print attributes) <td>Ok
 <tr><th>Trailing semicolon or comma (PRINT/LPRINT) <td>Ok
 <tr><th>WRITE #/WRITE <td>Ok
 <tr><th>INPUT/LINE INPUT/INPUT #/LINE INPUT # <td>Ok
 <tr><th>REM <td>Ok <td>Only valid after a numeric label, a statement separator, or a THEN/ELSE keyword.
 <tr><th>DEFINT,DEFLNG,DEFSTR,DEFSNG,DEFDBL <td>Ok
 <tr><th>_DEFINE range AS type <td>Ok <td>QB64 extension
 <tr><th>Error handling: ON ERROR GOTO n, ON ERROR GOTO 0, RESUME, RESUME NEXT, ERROR <td>Partial <td>Bug: ON ERROR GOTO 0 in error handler will not cause a runtime error.
 <tr><th>Control flow: GOTO, GOSUB, RETURN <td>Ok <td>Compiled code requires GCC, ICC or Clang++ to build.
 <tr><th>GO TO <td>Ok <td>Interpreted as GOTO. \"GO\" is not a reserved word though.
 <tr><th>Control flow: EXIT FOR, EXIT DO, EXIT SUB, EXIT FUNCTION, EXIT DEF <td>Ok <td>EXIT SUB/EXIT FUNCTION/EXIT DEF are interchangeable. WHILE...WEND is transparent to EXIT DO. There is no EXIT SELECT.
 <tr><th>Control flow: STOP, END, SYSTEM <td>Ok
 <tr><th>Logical operators: XOR, OR, AND, NOT <td>Ok 
 <tr><th>Logical operator: EQV <td>Ok <td>a EQV b is translated to NOT(a XOR b) behind the scenes
 <tr><th>Logical operator: IMP <td>Ok <td>a IMP b is translated to (NOT a)OR(b) behind the scenes
 <tr><th>Logical operators: _SHL, _SHR <td>Ok <td>QBC extensions (arithmetic left and right shifts)
 <tr><th>Comparators: &lt;, &lt;=, >, >=, =, &lt;> <td>Ok <td> >&lt;, =&lt;, => are accepted misspellings
 <tr><th>Duality of AND, OR, NOT <td>Ok <td>Compiler automatically decides where AND is converted into & and where into &&; similarly for OR into | or ||, and NOT into ! or ~
 <tr><th>Shortcut evaluation of AND and OR <td>Ok <td>Where compiler automatically deduced the desired action is comparison and not the calculation of binary value
 <tr><th>Arithmetic operators: +, -, *, ^ <td>Ok
 <tr><th>Arithmetic operator: / <td>Ok <td>Implicit conversion to SINGLE (for INTEGER operands and smaller), DOUBLE (for LONG operands) or _FLOAT (for _OFFSET operands)
 <tr><th>Arithmetic operator: \\ <td>Ok
 <tr><th>Automatic conversion of 2^n into 1 _SHL n<td>Ok <td>Category: optimization. Only when n is integer. Otherwise generates _EXP2(n).
 <tr><th>Automatic conversion of m*(1 _SHL n) into m _SHL n<td>Ok <td>Category: optimization
 <tr><th>Automatic conversion of m\(1 _SHL n) into m _SHR n<td>Ok <td>Category: optimization
 <tr><th>Numeric functions: SIN, COS, TAN, ATN, SQR, LOG, EXP <td>Ok <td>No range checking
 <tr><th>Numeric functions: _ASIN, _ACOS <td>Ok <td>QBC extensions. They will be generated automatically also if the program attempts to construct them from standard QB functions, such as EXP(x)-EXP(-x) which is automatically converted into _SINH(x)*2.
 <tr><th>Numeric functions: _SINH, _COSH, _TANH <td>Ok <td>QBC extensions. Automatic conversions.
 <tr><th>Numeric functions: _ASINH, _ACOSH, _ATANH <td>Ok <td>QBC extensions. Automatic conversions.
 <tr><th>Numeric functions: _ATAN2, _EXP2, _LOG2, _LOG10 <td>Ok <td>QBC extensions
 <tr><th>Numeric functions: INT, FIX, CINT, CLNG, CSNG, CDBL, ABS, SGN <td>Ok
 <tr><th>Implicit rounding towards nearest when assigning (LET or VAL) a non-integer value into an integer variable <td>Ok <td>As if CINT/CLNG was called (rather than INT/FIX, which round towards zero and truncate respectively)
 <tr><th>Implicit rounding towards nearest when READing or INPUTting a non-integer value into an integer variable <td>Broken <td>untested
 <tr><th>Pseudo random generator: RANDOMIZE, RND <td>Ok
 <tr><th>Array functions: LBOUND, UBOUND <td>Ok
 <tr><th>File functions: LOC, LOF, FREEFILE, INPUT$ <td>Ok
 <tr><th>File functions: FILEATTR <td>Unimplemented
 <tr><th>I/O: INP, PEEK, OUT, POKE, WAIT, DEF SEG=n <td>Partial <td>Emulates some common PC hardware:
   <ul>
    <li>OPL3 sound synthesizer: Full support (IN/OUT &H388-&H38B)
    <li>VGA DAC (IN/OUT &H387-&H389): Partial support in SCREEN 13
    <li>VGA SEQ/CRTC (IN/OUT &H3C2-&H3C5,&H3D4-&H3D5): Support for unchained \"tweaked\" modes
    <li>VGA VRAM (DEF SEG=&HA000): Supported in SCREEN 13
    <li>VGA VRAM (DEF SEG=&HB800): Supported in text modes
    <li>Raw keyboard input (IN &H60): Fully supported in graphics modes, partially in text modes
   </ul>
 <tr><th>Memory functions: VARSEG, VARPTR, VARPTR$ <td>Ok <td>VARPTR and VARSEG produce 32-bit (LONG) values. These two in conjunction produce a 64-bit offset on 64-bit systems.
 <tr><th>Memory functions: LEN <td>Ok <td>When non-string parameters. Usually evaluated at compile-time.
 <tr><th>Memory functions: FRE, SADD <td>Unimplemented
 <tr><th>String functions: STR$, LTRIM$, RTRIM$, LCASE$, UCASE$, INSTR, LEN, ASC, CHR$, HEX$, OCT$ <td>Ok <td> Always evaluated at compile-time if possible. Some combinations are replaced with efficient inline code where possible, to avoid creating string temporaries.
 <tr><th>String functions: MID$, LEFT$, RIGHT$ <td>Ok <td> Combinations of MID$, LEFT$ and RIGHT$ are optimized as an unit.
 <tr><th>String functions: SPACE$, STRING$ <td>Ok <td> Sometimes evaluated at compile-time.
 <tr><th>String functions: _BIN$ <td>Ok <td>QBC extension.
 <tr><th>String functions: VAL <td>Ok <td> VAL also accepts &Bxxx values (QB64 extension).
 <tr><th>System functions: TIME$, DATE$, TIMER, COMMAND$, ENVIRON$ <td>Ok
 <tr><th>Conversion functions: MKI$, MKL$, CVI, CVL <td>Ok <td>Portable
 <tr><th>Conversion functions: MKD$, MKS$, CVS, CVD <td>Ok <td>Supported, but portable only on compatible platforms (32-bit float and 64-bit double)
 <tr><th>Visual functions: CSRLIN, POS <td>Ok
 <tr><th>Visual functions: POINT, SCREEN <td>Partial
 <tr><th>Visual functions: _NEWIMAGE <td>Partial <td>QB64 extension
 <tr><th>PLAY statement <td>Ok <td>Three-channel sound support (Tandy emulation)
 <tr><th>PLAY function <td>Partial
 <tr><th>SOUND, BEEP <td>Ok
 <tr><th>NOISE statement <td>Ok <td>Tandy emulation
 <tr><th>ON PLAY ... GOSUB, PLAY ON, PLAY OFF, PLAY STOP <td>Partial <td>Timings may differ from QuickBASIC
 <tr><th>_SNDRAWLEN, _SNDRATE, _SNDRAW <td>Ok <td>QB64 extensions
 <tr><th>_SNDOPEN, _SNDPAUSED, _SNDPLAYING, _SNDCOPY, _SNDBAL, _SNDRAWOPEN, _SNDRAWDONE, _SNDCLOSE, _SNDSTOP, _SNDPAUSE, _SNDPLAY, _SNDPLAYCOPY <td>Unimplemented <td>QB64 extensions
 <tr><th>INKEY$ <td>Partial <td>Fully implemented in graphics modes, support is partial in text modes
 <tr><th>_KEYDOWN <td>Unimplemented <td>QB64 extension. Use INP(&H60) instead; it is fully implemented in graphics modes and partially in text modes.
 <tr><th>String statements: LSET, RSET, MID$ <td>Ok
 <tr><th>String statements: ASC <td>Ok <td>QB64 extension. This is not the ASC function. This is the statement: ASC(string,position) = bytevalue
 <tr><th>Control statements: SWAP, CLEAR <td>Ok
 <tr><th>File statements: CLOSE, GET, PUT, FIELD <td>Ok
 <tr><th>File statements: KILL, FILES, SEEK, CHDIR, MKDIR, RMDIR, WIDTH <td>Unimplemented
 <tr><th>Visual statements: LOCATE, SCREEN, COLOR, PALETTE, WIDTH, PALETTE USING <td>Partial
 <tr><th>Visual statements: VIEW PRINT, VIEW, WINDOW <td>Partial
 <tr><th>Visual statements: GET, PUT <td>Unimplemented
 <tr><th>Visual statements: CIRCLE, LINE, PAINT, PSET, DRAW, CLS <td>Ok <td>In supported graphics modes
 <tr><th>KEY ON, KEY OFF, KEY LIST, KEY, KEY(n) ON, KEY(n) OFF, KEY(n) STOP, ON KEY(n) GOSUB <td>Unimplemented
 <tr><th>STRIG(n) ON, STRIG(n) OFF, STRIG(n) STOP, ON STRIG(n) GOSUB <td>Unimplemented
 <tr><th>COM(n) ON, COM(n) OFF, COM(n) STOP, ON COM(n) GOSUB <td>Unimplemented
 <tr><th>PEN ON, PEN OFF, PEN STOP, ON PEN GOSUB <td>Unimplemented
 <tr><th>TIMER ON, TIMER OFF, TIMER STOP, ON TIMER GOSUB <td>Unimplemented
</table>

", '1.1. Features which are gained for free' => "

", '1.1.1. Memory allocation' => "

In modern operating systems, the memory allocation is designed so
that the user doesn't have to care about it. We don't have to meddle
with EMS/XMS or any other kind of perverse system the hardware requires
for memory allocation.<br>
So if you want to say <code>DIM area(1048576) AS INTEGER</code>,
it's fine!<br>

", '1.1.1. Hardware services' => "

In *nix systems, all the devices have been designed so that you
can use them by just opening the appropriate file from <code>/dev</code>
directory. For example, if you wanted to record and play with your soundcard,
you could do <code>OPEN \"/dev/dsp\" FOR BINARY AS #1</code>,
and that's fine. You read there (record), you write there (play).<br>
Of course this won't work in Windows systems.<br>
Other examples could be floppy disks, frame buffer consoles etc.<br>
<small>This isn't the whole truth. Some devices require you to do
 ioctls before you can do anything useful. This will be considered.</small>

", '1.1. Extra features' => "

There are no plans for extra features yet, but internationalizations
like UTF-8 support would be nice.

", '1.1.1. Multitasking' => "

QuickBasic programs are usually designed to take 100% of the CPU time
all the time. This badly fits to multitasking environments we nowadays
have in modern operating systems.<br>
But history is history, and we have to support it.<br>
But we don't have to limit ourselves to it. Even if we couldn't
detect and convert <code>Ti#=TIMER:WHILE TIMER&lt;Ti#+1:WEND</code>
style loops to <code>USLEEP 1000000</code>, we could support things
like <code>USLEEP</code> and <code>FORK</code>. Just maybe.<br>
See your favourite POSIX manual if you don't know what those functions
mean.
 <p>
The <code>ON&nbsp;PLAY(n)</code> mechanism
(and <code>ON&nbsp;KEY(n)</code>,
and <code>ON&nbsp;TIMER(n)</code>,
and <code>ON&nbsp;STRIG(n)</code>,
and <code>ON&nbsp;PEN</code>,
and <code>ON&nbsp;COM(n)</code>) could also be
implemented as threads.
That way, we wouldn't need to prefix each statement with a
call to a checking routine as is done by QuicBASIC. (We still
need to do that for <code>ON&nbsp;ERROR</code>, though,
because of <code>RESUME</code> which may require repeating
the same statement.)

", '1. Copying' => "

qbc has been written by Joel Yliluoma, a.k.a.
<a href=\"http://iki.fi/bisqwit/\">Bisqwit</a>,<br>
and is distributed under the terms of the
<a href=\"http://www.gnu.org/licenses/licenses.html#GPL\">General Public License</a> (GPL).
 <p>
If you utilize qbc or parts of it for any purpose, the author
wishes to hear of it (and possibly participate), but it is not
mandatory for using this software.

", '1.1. Documentation' => "

Extensive documentation of the design of this compiler
can be found in the source package in the doc/ directory.

", '1. Requirements' => "

Requirements:
<ul>
 <li>GCC or Clang++</li>
 <li>libSDL (often a package called libsdl1.2-dev)</li>
 <li>libSlang (often a package called libslang2-dev)</li>
 <li>GNU make is recommended for building QBC.</li>
</ul>

", '1. "I want to start programming"' => "

Then learn programming. It's a slow journey which
requires patience and eagerness to learn new things.
 <p>
If you want to start programming with BASIC,
go and see <a href=\"http://www.darkbasic.com/\">DarkBasic</a>.

");
include '/WWW/progdesc.php';
