<!-- Edit progdesc.php and run ./make-readme.sh (PHP CLI and Pandoc) to regenerate this file. -->
# qbc - QuickBASIC clone compiler

## Project status

qbc compiles QuickBASIC programs into C++. By default, it also runs GCC to compile the C++ into native executables. The generated C++ files include the parts of the runtime that the program requires. You can also ask for just the C++ source.

Most of QuickBASIC is implemented, including text and file I/O, graphics and sound, plus selected QB64 extensions. Some features are missing though; they are listed below. For those, QBC accepts code, but translates them into code that produces a runtime error. Check the compiler warnings when porting a program.

## Building qbc

Use GNU make 4.3 or later, GCC and G++ with OpenMP support, and Perl for dependency generation. Both the build and the generated programs use `-std=c++26`. The compiler itself uses `std::format`. GCC 14.2 with the matching libstdc++ is one working combination. Generated code can use GNU label addresses and computed gotos for `GOSUB` and `RESUME`. Install re2c if you need to regenerate `lexer.cc` from `lexer.cc.re`.

``` sh
git clone --branch master --recurse-submodules https://github.com/bisqwit/qbc.git
cd qbc
make
./qbc --version
```

For an existing checkout, run `git submodule update --init --recursive` before `make`. The build uses Zopfli in `lib/zopfli` and TinyDeflate in `TinyDeflate` to pack and unpack the embedded runtime. It generates the parser tables and runtime fragments in `data/`.

Install the SDL2 development files (e.g. `libsdl2-dev` on Debian) to compile programs that use SDL graphics or audio. qbc looks for the flags with `sdl2-config`, then `pkg-config sdl2`, and falls back to `-lSDL2`. Dependencies follow the emitted runtime code. Even `SCREEN 0`, `CLEAR` and a program restart with `RUN` can pull in SDL2. You can build qbc and the text example below without SDL2.

## Compiling a program

``` sh
echo 'PRINT "Hello from QuickBASIC!"' > hello.bas
./qbc hello.bas -o hello
./hello
```

Pass exactly one source file or `-` for standard input. For `'$INCLUDE: 'file.bi'`, qbc resolves the path from the working directory where you invoked it. The C++ compiler's `-I` option does not change this. By default qbc needs write access beside the source (in the working directory for stdin) for a temporary C++ file. It removes the file after compilation. Without `-o` the usual executable name is `a.out`.

``` sh
./qbc -EE hello.bas > hello.cc
./qbc -fkeep-cpp hello.bas -o hello
echo 'PRINT COMMAND$' | ./qbc - -o args
./args first second
./qbc --help
```

The `args` program prints `first second`.

- `-EE` writes C++ to standard output without creating the temporary file or invoking the C++ compiler. When compiling this output yourself, supply `-std=c++26` and any required SDL2 flags and `-pthread`. Use `-v` on a normal build to see the command qbc runs.
- `-fkeep-cpp` compiles the program and leaves `hello-bas.cc` in this example. qbc replaces everything from the first dot in the input basename with `-bas.cc`. An existing file of that name will be overwritten.
- `-fcheck-subscripts` enables bounds checks for static arrays. `-fno-lines` suppresses C++ `#line` directives.
- `ON ERROR` or `RESUME` enables recovery with BASIC line tracking. Use `-fresume` to force recovery or `-fno-resume` to disable it. With recovery enabled, `-fno-erl` omits the location and sets `ERL` to `-1` in a handler. `-ferl` alone does not enable recovery.
- `-fno-error-messages` replaces built-in messages with `ERROR` and the number. For an unhandled error, the runtime also reports its origin and, on glibc, a backtrace. Compile with `-g` to help resolve addresses. See [Error.txt](https://github.com/bisqwit/qbc/blob/master/doc/Error.txt).
- `-fdiagnostics-color=auto`, `always` or `never` controls diagnostic colors. `-fstatic-functions` gives generated procedures internal linkage.
- qbc passes options such as `-o` and `-O2` to the C++ compiler. It uses `CXX` (default `c++`), `CPPFLAGS` and `CXXFLAGS` from the environment. Set `CXX` to one executable. qbc appends the two flag lists in that order, splitting on spaces without shell quoting.

## QuickBASIC compatibility

For larger examples, see [testcases/](https://github.com/bisqwit/qbc/tree/master/testcases). You can compile `nesmpaku.bas`, `nibbles.bas` and `gorilla.bas` with the SDL2 development files installed.

``` sh
./qbc testcases/nibbles.bas -o nibbles
```

### Language and control flow

- Both numbered lines and symbolic labels work with `GOTO`, `GOSUB` and `RETURN`. You can also use `ON ... GOTO` and `ON ... GOSUB`.
- qbc handles single-line and block `IF`, `FOR ... NEXT`, `WHILE ... WEND` and `DO ... LOOP` with a `WHILE` or `UNTIL` test at either end. A `FOR` loop evaluates its limit and step once. An empty `FOR` loop can become a call to `usleep`.
- `SELECT CASE` accepts lists, ranges, comparisons and `CASE ELSE`. `ELSE` must stand alone. qbc can use a C++ switch for constant integers and a hash table for constant strings.
- Procedures include `SUB`, `FUNCTION` and single-line or multiline `DEF FN`. Use `DECLARE` for forward declarations, especially to distinguish a function call from an array reference. Arguments normally pass by reference. `BYVAL` is available for scalar arguments.
- `ON ERROR GOTO`, `ERROR`, `ERR`, `ERL` and `RESUME` support error handlers. Keep a handler in the same procedure as the failing statement. `ERL` normally reports the most recent numeric label in that file and scope, or zero before the first one. `RESUME` retries the statement, `RESUME NEXT` skips it and `RESUME label` continues at the named target.
- `RUN` restarts the current program at the beginning or at a specified module line or label, even from a procedure or event handler. It clears module variables, closes files, resets traps and playback, and rewinds `DATA`. `CLEAR` alone leaves the `DATA` position unchanged. Loading a different program with `RUN "file.bas"` is unavailable.

### Values and arrays

| Feature | Behavior |
|----|----|
| Numeric types | `INTEGER` (`%`) and `LONG` (`&`) are 16- and 32-bit signed integers. `SINGLE` (`!`) and `DOUBLE` (`#`) map to C++ `float` and `double`. |
| Extended types | `_BYTE` (`%%`) and `_OFFSET` (`%&`) provide 8- and 64-bit integers. `_FLOAT` (`##`) uses C++ `long double`. Use `_BIT * n` (`` `n ``) for a specified bit width. Widths above 64 use the corresponding offset representation. Prefix an integer type with `_UNSIGNED` or its suffix with `~`, as in `` flag~`4 ``. |
| Strings | `STRING` (`$`) has variable length. Assigning to `STRING * n` (suffix `$n`) truncates or pads with spaces. `LSET` and `RSET` preserve the destination width. `MID$` works as both a function and an assignment target. |
| String operations | Use `LEFT$`, `RIGHT$`, `INSTR`, `LEN`, `LTRIM$`, `RTRIM$`, `LCASE$` and `UCASE$`. The extension `ASC(s$, i) = n` replaces a byte in a string. |
| Declarations | Implicit variables, `CONST`, `DEFINT` and related defaults, `TYPE ... END TYPE`, `STATIC` and `SHARED` are supported. qbc warns about `COMMON` and treats it as `DIM`. |
| Arrays | `DIM`, `OPTION BASE`, `$STATIC`, `$DYNAMIC`, `LBOUND`, `UBOUND` and `ERASE` are available. `REDIM` discards the old contents of a dynamic array. Its rank stays fixed. qbc rejects `REDIM` on static arrays and array parameters. See [ArrayTypes.txt](https://github.com/bisqwit/qbc/blob/master/doc/ArrayTypes.txt) for bounds checking and multidimensional parameter limitations. |
| Data and conversions | `DATA`, `READ` and `RESTORE` handle embedded data. `VAL` accepts D exponents. Binary conversions include `MKI$`, `MKL$`, `MKS$`, `MKD$` and their `CV` counterparts. |
| Expressions | Arithmetic, comparisons, integer division, `MOD`, logical operators including `EQV` and `IMP`, math functions, `RND` and `RANDOMIZE`. Extensions include `_SHL`, `_SHR`, `_BIN$` and `_ATAN2`. |

### Terminal and file I/O

`PRINT` (or `?`), `PRINT USING`, `WRITE`, `INPUT` and `LINE INPUT` work with the console and numbered files. `INKEY$` reads keys in the terminal and in SDL2 windows, including extended keys such as the arrows. `INPUT$` reads a specified number of characters. Console `INPUT` checks a complete response before updating variables. Redirected `INPUT` and `LINE INPUT` echo the response to standard output.

On a UTF-8 terminal qbc normally converts CP437 display characters to UTF-8. Use `-ftty-cp437` or `-fno-tty-cp437` to override the locale check. File and redirected output retain the original bytes.

- `OPEN` accepts both syntaxes and supports `INPUT`, `OUTPUT`, `APPEND`, `RANDOM` and `BINARY`. File locking uses the host's `flock`.
- Use `GET`, `PUT` and `FIELD` for record I/O, and the `SEEK` statement to reposition a file. File functions include `FREEFILE`, `EOF`, `LOC`, `LOF` and `FILEATTR`. `SEEK` counts from 1, in records for `RANDOM` and bytes otherwise. `LOC` reports the current byte offset for `BINARY`, or the offset divided by the record size for `RANDOM` and by 128 for sequential files.
- `WIDTH #` sets the output width of a file. Console `WIDTH` supports 40 or 80 columns and 25, 43 or 50 rows on the emulated terminal grid. The host terminal keeps its size.
- `FILES` uses host filename patterns. `KILL`, `CHDIR`, `MKDIR` and `RMDIR` operate on the host filesystem.

### Host environment

`COMMAND$` joins the program arguments with spaces. `ENVIRON$(name$)` reads an environment variable and `ENVIRON$(n)` reads the nth entry, starting at 1. `ENVIRON "name=value"` changes the running program's environment. `SYSTEM` accepts an optional exit status. `END` exits normally, while a standalone `STOP` raises error 80.

`TIMER` reads elapsed wall time since local midnight. `DATE$` and `TIME$` read the host clock. Assigning to them attempts to set the system clock and can fail for lack of permission.

### Graphics, sound and hardware

| Feature | Implementation and limits |
|----|----|
| Display | `SCREEN 0` for text and modes 1 through 4 and 7 through 13 for graphics. Only page zero is available. You can also pass a handle from `_NEWIMAGE` to `SCREEN` and update the window explicitly with `_DISPLAY`. This switches to manual updates until the next screen selection. After graphics, `SCREEN 0` displays text in the SDL window. |
| Drawing | `PSET`, `PRESET`, `POINT`, `LINE`, `CIRCLE`, `DRAW`, solid `PAINT`, `VIEW`, `WINDOW`, `PMAP` and `PALETTE`. See [ViewAndWindow.txt](https://github.com/bisqwit/qbc/blob/master/doc/ViewAndWindow.txt) for coordinate conversion and the graphics array format. String patterns for `PAINT` are unavailable. |
| Sprites | Graphics `GET` captures a rectangle into a numeric array. `PUT` supports `PSET`, `PRESET`, `AND`, `OR` and `XOR` (the default). This works in the classic graphics modes, but excludes 32-bit images. |
| Sound | `PLAY` accepts up to three voices. The mixer also handles `SOUND`, three-argument `NOISE` and raw samples via `_SNDRAW`. `_SNDRATE` returns 44100 and `_SNDRAWLEN` gives the longest queue in seconds. `BEEP` sends a bell only when stdout is a terminal. See [PlayTiming.txt](https://github.com/bisqwit/qbc/blob/master/doc/PlayTiming.txt) for optional PC speaker and Tandy timing models. |
| Playback status | `PLAY(n)` counts waiting notes. `ON PLAY` can refill the background queue. |
| I/O ports | `INP(&H60)` reads keyboard scan codes in graphics modes. Bit 0 of `INP(&H64)` signals a queued byte. `OUT` handles VGA palette writes at `&H3C8` and `&H3C9`. Some other port operations request direct access through Linux `ioperm`. |
| Emulation | Partial emulation includes text and mode 13 video memory (`DEF SEG`, `PEEK`, `POKE`), selected VGA Mode X register writes, keyboard flags at address 1047 and AdLib ports `&H388` through `&H38B`. |

Use `VARPTR$` for variable references in `DRAW` and `PLAY`. Keep the referenced variable alive. These strings contain native addresses and are specific to the running process. Outside the emulated ranges `PEEK` and `POKE` can access native process memory. Invalid addresses can crash the program.

### Event handling

A handler is a module-level label or line number, even when registered from a `SUB` or `FUNCTION`. For example, this program prints two ticks and exits.

```
ON TIMER(1) GOSUB tick
TIMER ON
DO WHILE ticks% < 2
LOOP
END
tick:
ticks% = ticks% + 1
PRINT ticks%
RETURN
```

- `ON TIMER(n) GOSUB label` sets a recurring interval of 1 to 86400 seconds. The clock is monotonic. Missed intervals coalesce into one pending event.
- `ON KEY(n) GOSUB label` handles F1 to F10 (1–10), up, left, right and down (11–14), user-defined keys (15–25) and F11/F12 (30/31). For example, `KEY 15, CHR$(0) + CHR$(30)` defines an unmodified A. Terminals cannot report every modifier or distinguish all physical keys. SDL also exposes raw scan codes through `INP(&H60)`.
- `KEY 1, "hello"` assigns a function-key string of up to 15 bytes. `KEY ON` and `KEY OFF` show and hide the bottom row. `KEY LIST` prints the assignments. A trapped key takes precedence over its string and is consumed before `INKEY$`.
- `ON PLAY(n) GOSUB label` triggers when the number of waiting notes drops from n to n−1 (1–32). Each voice has 32 records. Explicit rests count as notes, while automatic articulation gaps use space only. `PLAY(n)` ignores its numeric argument, reports the first voice in background mode and returns zero in foreground mode. A note leaves the count when the mixer starts it.

Use `TIMER ON`, `KEY(n) ON` or `PLAY ON` to enable a handler. `STOP` retains one pending event and `OFF` discards it. `KEY(0)` controls all keys together. A target of zero unregisters the handler. `RETURN` resumes the interrupted code. The same trap cannot re-enter itself. `RETURN label` transfers control to the main program and discards the interrupted call chain.

A helper thread sets a flag every 5 ms while the main thread services SDL and dispatches handlers between statements and on loop back edges. This interval is a polling target. A blocking statement can delay dispatch. `SLEEP` wakes for enabled events, including when its duration is omitted or zero. qbc normally enables event checks when it finds a handler. Use `-fevents` or `-fno-events` to override the default. Disabling BASIC handlers still allows SDL window updates.

### Unsupported operations

Many unsupported operations produce a compile-time warning and raise BASIC error 73 (advanced feature unavailable) if executed. `ON ERROR` can trap this error. Examples include the operations below.

- `SHELL`, `RUN` with a filename, `IOCTL`, `IOCTL$`, Microsoft Binary Format conversions and opening DOS devices such as `CON:` or `SCRN:`. Device names are checked at runtime. `WIDTH` with a device name also raises error 73.
- Event traps for `COM`, `PEN` and `STRIG`.
- `_KEYDOWN` and sound file operations such as `_SNDOPEN` and `_SNDPLAY`.

Printer operations (`LPRINT`, `LPOS` and `WIDTH LPRINT`) raise error 68 (device unavailable). `FRE` returns a placeholder. `ERDEV` and `ERDEV$` return zero and the empty string. `_DONTBLEND`, `_SNDBAL` and `_SNDRAWDONE` have no effect.

## Source and tests

`language/` defines statement and function syntax and supplies runtime code. `macro/` contains shared runtime components. `parser.cc` handles the rest of the grammar and `compile.cc` emits C++. Start with [SourceLayout.txt](https://github.com/bisqwit/qbc/blob/master/doc/SourceLayout.txt) for the build and compiler structure. To add a built-in, see [Statements.txt](https://github.com/bisqwit/qbc/blob/master/doc/Statements.txt) and [LanguagePattern.txt](https://github.com/bisqwit/qbc/blob/master/doc/LanguagePattern.txt).

From the source directory, run these Python 3 tests after building qbc.

``` sh
python3 tests/qbc-regressions.py ./qbc
python3 tests/qbc-syntax.py ./qbc
python3 tests/qbc-events.py ./qbc
python3 tests/qbc-error-trace.py ./qbc
```

The first command builds and runs small programs and checks diagnostics. The second generates syntax cases from the language definitions and translates them to C++. Add `--native` to compile that C++ too. The third checks native event handling with a pseudo-terminal and dummy SDL devices. The fourth checks runtime error reports with and without recovery. Install SDL2 development files for the full native tests. The [tests/](https://github.com/bisqwit/qbc/tree/master/tests) directory also has scripts for formatted output, keyboard input, graphics and audio.

## Copying

qbc was written by Joel Yliluoma, a.k.a. [Bisqwit](https://iki.fi/bisqwit/), and is distributed under the GNU General Public License. See [COPYING](https://github.com/bisqwit/qbc/blob/master/COPYING) for the license text (version 2).

If you use qbc or parts of it, the author would like to hear about it and might like to participate. This is entirely optional.
