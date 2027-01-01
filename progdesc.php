<?php
//TITLE=QuickBASIC clone compiler (incomplete)

$title = 'QuickBASIC clone compiler';
$progname = 'qbc';
$git = 'https://github.com/bisqwit/qbc.git';

$text = array(
    '1. Project status' => <<<'HTML'
<p>qbc compiles QuickBASIC programs into C++.
By default, it also runs GCC to compile the C++ into native executables.
The generated C++ files include the parts of the runtime that the program requires.
You can also ask for just the C++ source.</p>

<p>Most of QuickBASIC is implemented,
including text and file I/O, graphics and sound, plus selected QB64
extensions. Some features are missing though; they are listed below.
For those, QBC accepts code, but translates them into code that produces
a runtime error. Check the compiler warnings when porting a program.</p>
HTML,

    '1. Building qbc' => <<<'HTML'
<p>Use GNU make 4.3 or later, GCC and G++ with OpenMP support, and Perl
for dependency generation. Both the build and the generated programs use
<code>-std=c++26</code>. The compiler itself uses <code>std::format</code>.
GCC 14.2 with the matching libstdc++ is one working combination.
Generated code can use GNU label addresses and computed gotos for
<code>GOSUB</code> and <code>RESUME</code>. Install re2c if you need to
regenerate <code>lexer.cc</code> from <code>lexer.cc.re</code>.</p>

<pre><code class="language-sh">git clone --recurse-submodules https://github.com/bisqwit/qbc.git
cd qbc
make
./qbc --version</code></pre>

<p>For an existing checkout, run <code>git submodule update --init --recursive</code>
before <code>make</code>. The build uses Zopfli in <code>lib/zopfli</code>
and TinyDeflate in <code>TinyDeflate</code> to pack and unpack the embedded
runtime. It generates the parser tables and runtime fragments in <code>data/</code>.</p>

<p>Install the SDL2 development files (e.g. <code>libsdl2-dev</code> on Debian)
to compile programs that use SDL graphics or audio. qbc looks for the flags
with <code>sdl2-config</code>, then <code>pkg-config sdl2</code>, and falls
back to <code>-lSDL2</code>. You can build qbc and the text example below without SDL2.</p>
HTML,

    '1. Compiling a program' => <<<'HTML'
<pre><code class="language-sh">echo 'PRINT "Hello from QuickBASIC!"' &gt; hello.bas
./qbc hello.bas -o hello
./hello</code></pre>

<p>Pass one source file per invocation. You can include more source with
<code>'$INCLUDE: 'file.bi'</code> in BASIC. qbc normally creates a temporary
C++ file beside the input and removes it after compilation. The source
directory must be writable for this step.</p>

<pre><code class="language-sh">./qbc -EE hello.bas &gt; hello.cc
./qbc -fkeep-cpp hello.bas -o hello
./qbc --help</code></pre>

<ul>
 <li><code>-EE</code> writes C++ to standard output and stops before compilation.</li>
 <li><code>-fkeep-cpp</code> compiles the program and leaves <code>hello-bas.cc</code>
     in this example. An existing file of that name will be overwritten.</li>
 <li><code>-fcheck-subscripts</code> enables bounds checks for static arrays.
     <code>-fno-lines</code> suppresses C++ <code>#line</code> directives.</li>
 <li>qbc normally enables error recovery and BASIC line tracking as needed.
     Use <code>-fresume</code> and <code>-ferl</code> to request them explicitly,
     or <code>-fno-resume</code> and <code>-fno-erl</code> to disable them.</li>
 <li>qbc passes options such as <code>-o</code> and <code>-O2</code> to the
     C++ compiler. It uses <code>CXX</code> (default <code>c++</code>),
     <code>CPPFLAGS</code> and <code>CXXFLAGS</code> from the environment.</li>
</ul>
HTML,

    '1. QuickBASIC compatibility' => <<<'HTML'
<p>For larger examples, see <a href="https://github.com/bisqwit/qbc/tree/dev/testcases">testcases/</a>.
You can compile <code>nesmpaku.bas</code>, <code>nibbles.bas</code> and
<code>gorilla.bas</code> with the SDL2 development files installed.</p>

<pre><code class="language-sh">./qbc testcases/nibbles.bas -o nibbles</code></pre>
HTML,

    '1.1. Language and control flow' => <<<'HTML'
<ul>
 <li>Both numbered lines and symbolic labels work with <code>GOTO</code>,
     <code>GOSUB</code> and <code>RETURN</code>. You can also use
     <code>ON ... GOTO</code> and <code>ON ... GOSUB</code>.</li>
 <li>qbc handles single-line and block <code>IF</code>, <code>FOR ... NEXT</code>,
     <code>WHILE ... WEND</code> and <code>DO ... LOOP</code> with a
     <code>WHILE</code> or <code>UNTIL</code> test at either end.
     A <code>FOR</code> loop evaluates its limit and step once.
     An empty <code>FOR</code> loop can become a call to <code>usleep</code>.</li>
 <li><code>SELECT CASE</code> accepts lists, ranges, comparisons and
     <code>CASE ELSE</code>. qbc can use a C++ switch for constant integers
     and a hash table for constant strings.</li>
 <li>Procedures include <code>SUB</code>, <code>FUNCTION</code> and
     single-line or multiline <code>DEF FN</code>. Use <code>DECLARE</code>
     for forward declarations, especially to distinguish a function call
     from an array reference. Arguments normally pass by reference.
     <code>BYVAL</code> is available for scalar arguments.</li>
 <li><code>ON ERROR GOTO</code>, <code>ERROR</code>, <code>ERR</code>,
     <code>ERL</code> and <code>RESUME</code> support error handlers.
     <code>ERL</code> reports the most recent numeric BASIC label, even
     when the failing statement is on a subsequent unnumbered line.</li>
 <li><code>RUN</code> restarts the current program at the beginning or at
     a specified line or label. It clears variables and rewinds <code>DATA</code>.
     Loading a different program with <code>RUN "file.bas"</code> is unavailable.</li>
</ul>
HTML,

    '1.1. Values and arrays' => <<<'HTML'
<table>
 <tr><th>Feature</th><th>Behavior</th></tr>
 <tr><td>Numeric types</td><td><code>INTEGER</code> (<code>%</code>) and
     <code>LONG</code> (<code>&amp;</code>) are 16- and 32-bit signed integers.
     <code>SINGLE</code> (<code>!</code>) and <code>DOUBLE</code> (<code>#</code>)
     map to C++ <code>float</code> and <code>double</code>.</td></tr>
 <tr><td>Extended types</td><td>qbc also provides <code>_BYTE</code> (<code>%%</code>),
     <code>_OFFSET</code> (<code>%&amp;</code>), <code>_FLOAT</code> (<code>##</code>), <code>_BIT * n</code>  (<code>`n</code>)
     and <code>_UNSIGNED</code> (<code>~</code>) integer variants. Bit widths above 64 fall
     back to the corresponding <code>_OFFSET</code> type.</td></tr>
 <tr><td>Strings</td><td><code>STRING</code> (<code>$</code>) has variable length.
     Assigning to <code>STRING * n</code> truncates or pads with spaces.
     <code>LSET</code> and <code>RSET</code> preserve the destination width.
     <code>MID$</code> works as both a function and an assignment target.</td></tr>
 <tr><td>String operations</td><td>Use <code>LEFT$</code>, <code>RIGHT$</code>,
     <code>INSTR</code>, <code>LEN</code>, <code>LTRIM$</code>, <code>RTRIM$</code>,
     <code>LCASE$</code> and <code>UCASE$</code>. The extension
     <code>ASC(s$, i) = n</code> replaces a byte in a string.</td></tr>
 <tr><td>Declarations</td><td>Implicit variables, <code>CONST</code>, <code>DEFINT</code>
     and related defaults, <code>TYPE ... END TYPE</code>, <code>STATIC</code> and
     <code>SHARED</code> are supported. qbc warns about <code>COMMON</code> and
     treats it as <code>DIM</code>.</td></tr>
 <tr><td>Arrays</td><td><code>DIM</code>, <code>OPTION BASE</code>, <code>$STATIC</code>,
     <code>$DYNAMIC</code>, <code>LBOUND</code>, <code>UBOUND</code> and <code>ERASE</code>
     are available. <code>REDIM</code> discards the old contents of a dynamic array.
     qbc rejects <code>REDIM</code> on an array parameter.</td></tr>
 <tr><td>Data and conversions</td><td><code>DATA</code>, <code>READ</code> and
     <code>RESTORE</code> handle embedded data. <code>VAL</code> accepts D exponents.
     Binary conversions include <code>MKI$</code>, <code>MKL$</code>, <code>MKS$</code>,
     <code>MKD$</code> and their <code>CV</code> counterparts.</td></tr>
 <tr><td>Expressions</td><td>Arithmetic, comparisons, integer division, <code>MOD</code>,
     logical operators including <code>EQV</code> and <code>IMP</code>, math functions,
     <code>RND</code> and <code>RANDOMIZE</code>. Extensions include <code>_SHL</code>,
     <code>_SHR</code>, <code>_BIN$</code> and <code>_ATAN2</code>.</td></tr>
</table>
HTML,

    '1.1. Terminal and file I/O' => <<<'HTML'
<p><code>PRINT</code> (or <code>?</code>), <code>PRINT USING</code>, <code>WRITE</code>,
<code>INPUT</code> and <code>LINE INPUT</code> work with the console and numbered
files. <code>INKEY$</code> reads keys in the terminal and in SDL2 windows,
including extended keys such as the arrows. <code>INPUT$</code> reads a
specified number of characters.</p>

<p>On a UTF-8 terminal qbc normally converts CP437 display characters to UTF-8.
Use <code>-ftty-cp437</code> or <code>-fno-tty-cp437</code> to override the
locale check. File and redirected output retain the original bytes.</p>

<ul>
 <li><code>OPEN</code> accepts both syntaxes and supports <code>INPUT</code>,
     <code>OUTPUT</code>, <code>APPEND</code>, <code>RANDOM</code> and <code>BINARY</code>.
     File locking uses the host's <code>flock</code>.</li>
 <li>Use <code>GET</code>, <code>PUT</code> and <code>FIELD</code> for record I/O,
     and the <code>SEEK</code> statement to reposition a file. File functions include
     <code>FREEFILE</code>, <code>EOF</code>, <code>LOC</code>, <code>LOF</code>
     and <code>FILEATTR</code>.</li>
 <li><code>WIDTH #</code> sets the output width of a file. Console <code>WIDTH</code>
     changes the emulated text grid. The host terminal keeps its size.</li>
 <li><code>FILES</code> uses host filename patterns. <code>KILL</code>,
     <code>CHDIR</code>, <code>MKDIR</code> and <code>RMDIR</code> operate
     on the host filesystem.</li>
</ul>
HTML,

    '1.1. Graphics, sound and hardware' => <<<'HTML'
<table>
 <tr><th>Feature</th><th>Implementation and limits</th></tr>
 <tr><td>Display</td><td><code>SCREEN 0</code> for text and modes 1 through 4 and
     7 through 13 for graphics. Only page zero is available. You can also pass
     a handle from <code>_NEWIMAGE</code> to <code>SCREEN</code> and update
     the window explicitly with <code>_DISPLAY</code>.</td></tr>
 <tr><td>Drawing</td><td><code>PSET</code>, <code>PRESET</code>, <code>POINT</code>,
     <code>LINE</code>, <code>CIRCLE</code>, <code>DRAW</code>, solid <code>PAINT</code>,
     <code>VIEW</code>, <code>WINDOW</code> and <code>PALETTE</code>.
     String patterns for <code>PAINT</code> are unavailable.</td></tr>
 <tr><td>Sprites</td><td>Graphics <code>GET</code> captures a rectangle into a numeric
     array. <code>PUT</code> supports <code>PSET</code>, <code>PRESET</code>,
     <code>AND</code>, <code>OR</code> and <code>XOR</code> (the default).
     This works in the classic graphics modes, but excludes 32-bit images.</td></tr>
 <tr><td>Sound</td><td><code>PLAY</code> accepts up to three voices. The mixer
     also handles <code>SOUND</code>, three-argument <code>NOISE</code> and
     raw samples via <code>_SNDRAW</code>. <code>BEEP</code> uses the terminal bell.</td></tr>
 <tr><td>Playback status</td><td><code>PLAY(n)</code> counts waiting notes.
     <code>ON PLAY</code> can refill the background queue.</td></tr>
 <tr><td>I/O ports</td><td><code>INP(&amp;H60)</code> reads keyboard scan
     codes in graphics modes. <code>OUT</code> handles VGA palette writes at
     <code>&amp;H3C8</code> and <code>&amp;H3C9</code>. Some other port operations
     request direct access through Linux <code>ioperm</code>.</td></tr>
 <tr><td>Emulation</td><td>Partial emulation includes text and mode 13 video
     memory (<code>DEF SEG</code>, <code>PEEK</code>, <code>POKE</code>)
     and AdLib ports <code>&amp;H388</code> through <code>&amp;H38B</code>.</td></tr>
</table>
HTML,

    '1.1. Event handling' => <<<'HTML'
<p>A handler is a module-level label or line number, even when registered from
a <code>SUB</code> or <code>FUNCTION</code>. For example, this program prints
two ticks and exits.</p>

<pre><code class="language-basic">ON TIMER(1) GOSUB tick
TIMER ON
DO WHILE ticks% &lt; 2
LOOP
END
tick:
ticks% = ticks% + 1
PRINT ticks%
RETURN</code></pre>

<ul>
 <li><code>ON TIMER(n) GOSUB label</code> sets a recurring interval of 1 to
     86400 seconds. The clock is monotonic. Missed intervals coalesce into
     one pending event.</li>
 <li><code>ON KEY(n) GOSUB label</code> handles F1 to F10 (1–10), up, left,
     right and down (11–14), user-defined keys (15–25) and F11/F12 (30/31).
     For example, <code>KEY 15, CHR$(0) + CHR$(30)</code> defines an unmodified A.
     Terminals cannot report every modifier or distinguish all physical keys.
     SDL also exposes raw scan codes through <code>INP(&amp;H60)</code>.</li>
 <li><code>KEY 1, "hello"</code> assigns a function-key string of up to 15 bytes.
     <code>KEY ON</code> and <code>KEY OFF</code> show and hide the bottom row.
     <code>KEY LIST</code> prints the assignments. A trapped key takes precedence
     over its string and is consumed before <code>INKEY$</code>.</li>
 <li><code>ON PLAY(n) GOSUB label</code> triggers when the number of waiting
     notes drops from n to n−1 (1–32). Each voice has 32 records. Explicit rests
     count as notes, while automatic articulation gaps use space only.
     <code>PLAY(n)</code> ignores its numeric argument, reports the first voice
     in background mode and returns zero in foreground mode. A note leaves the
     count when the mixer starts it.</li>
</ul>

<p>Use <code>TIMER ON</code>, <code>KEY(n) ON</code> or <code>PLAY ON</code>
to enable a handler. <code>STOP</code> retains one pending event and
<code>OFF</code> discards it. <code>KEY(0)</code> controls all keys together.
A target of zero unregisters the handler. <code>RETURN</code> resumes the
interrupted code. The same trap cannot re-enter itself.
<code>RETURN label</code> transfers control to the main program and discards
the interrupted call chain.</p>

<p>A helper thread sets a flag every 5 ms while the main thread services SDL
and dispatches handlers between statements and on loop back edges. This
interval is a polling target. A blocking statement can delay dispatch.
<code>SLEEP</code> wakes for enabled events, including when its duration is
omitted or zero. Use <code>-fno-events</code> to disable handler dispatch.</p>
HTML,

    '1.1. Unsupported operations' => <<<'HTML'
<p>Many unsupported operations produce a compile-time warning and raise
BASIC error 73 (advanced feature unavailable) if executed.
<code>ON ERROR</code> can trap this error. Examples include the operations below.</p>
<ul>
 <li><code>SHELL</code>, <code>RUN</code> with a filename, <code>IOCTL</code>,
     <code>IOCTL$</code>, Microsoft Binary Format conversions and opening
     DOS devices such as <code>CON:</code> or <code>SCRN:</code>.</li>
 <li>Event traps for <code>COM</code>, <code>PEN</code> and <code>STRIG</code>.</li>
 <li><code>_KEYDOWN</code> and sound file operations such as
     <code>_SNDOPEN</code> and <code>_SNDPLAY</code>.</li>
</ul>
<p>Printer operations (<code>LPRINT</code>, <code>LPOS</code> and
<code>WIDTH LPRINT</code>) raise error 68 (device unavailable).
<code>FRE</code> returns a placeholder. <code>_DONTBLEND</code> and
<code>_SNDBAL</code> have no effect.</p>
HTML,

    '1. Source and tests' => <<<'HTML'
<p><code>language/</code> defines statement and function syntax and supplies
runtime code. <code>macro/</code> contains shared runtime components.
<code>parser.cc</code> handles the rest of the grammar and
<code>compile.cc</code> emits C++. The design notes in
<a href="https://github.com/bisqwit/qbc/tree/dev/doc">doc/</a> include
descriptions of earlier implementations.</p>

<p>From the source directory, run these Python 3 tests after building qbc.</p>
<pre><code class="language-sh">python3 tests/qbc-regressions.py ./qbc
python3 tests/qbc-syntax.py ./qbc
python3 tests/qbc-events.py ./qbc</code></pre>

<p>The first command builds and runs small programs and checks diagnostics.
The second generates syntax cases from the language definitions and translates
them to C++. Add <code>--native</code> to compile that C++ too.
The third checks native event handling with a pseudo-terminal and dummy
SDL devices. The <a href="https://github.com/bisqwit/qbc/tree/dev/tests">tests/</a>
directory also has scripts for formatted output, keyboard input,
graphics and audio.</p>
HTML,

    '1. Copying' => <<<'HTML'
<p>qbc was written by Joel Yliluoma, a.k.a.
<a href="https://iki.fi/bisqwit/">Bisqwit</a>, and is distributed under the
GNU General Public License. See
<a href="https://github.com/bisqwit/qbc/blob/dev/COPYING">COPYING</a>
for the license text (version 2).</p>

<p>If you use qbc or parts of it, the author would like to hear about it
and might like to participate. This is entirely optional.</p>
HTML
);

// Allow tools to load the metadata and section bodies without the website.
if (!defined('QBC_PROGDESC_ONLY'))
{
    include '/WWW/progdesc.php';
}
