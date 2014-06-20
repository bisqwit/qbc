VERSION=0.7.0

include Makefile.sets

all: qbc

MACRO_FILES=\
	macro/adlib_emu.hh macro/ascmid.hh macro/bittypes.hh macro/Blip_Buffer.hh macro/circle.hh macro/console_input_graphics.hh macro/consolestream.hh macro/data.hh macro/dates.hh macro/dbopl.hh macro/defseg.hh macro/dynarray.hh macro/erl.hh macro/err.hh macro/error_core.hh macro/error_framework_brief.hh macro/error_framework_full.hh macro/error_framework_none.hh macro/error_from_errno.hh macro/event.hh macro/filedescriptor.hh macro/gosub.hh macro/gosubpop.hh macro/gosubpush.hh macro/gosubstack.hh macro/init_exit.hh macro/inputimplement.hh macro/inputstreambase.hh macro/instr.hh macro/ioperm.hh macro/likely.hh macro/line.hh macro/magicarray_dynamic.hh macro/magicarray.hh macro/magicarray_static.hh macro/mixer.hh macro/open.hh macro/open_old.hh macro/paint.hh macro/play.hh macro/printstreambase.hh macro/printusing.hh macro/qbfistream.hh macro/qbfpstream.hh macro/randomize.hh macro/randseed.hh macro/rawaudio.hh macro/readfrom.hh macro/rectangle.hh macro/rndfunc.hh macro/screen_base.hh macro/screen_graphics.hh macro/screen_terminal.hh macro/sn76496.hh macro/spc_tab.hh macro/squarewave.hh macro/staticboundcheck.hh macro/staticbound.hh macro/stdin.hh macro/stdout.hh macro/stream.hh macro/stream_input.hh macro/stream_output.hh macro/stream_printer.hh macro/times_dates.hh macro/times.hh macro/tweakmode.hh macro/types.hh macro/varptr_readnum.hh macro/varptr_readstr.hh macro/varptr_tags.hh


LANGUAGE_FILES=\
	language/abs.hh language/acos.hh language/acosh.hh language/asc.hh language/asin.hh language/asinh.hh language/atan2.hh language/atan.hh language/atanh.hh language/beep.hh language/bins.hh language/cdbl.hh language/chdir.hh language/chrs.hh language/cint.hh language/circle.hh language/clear.hh language/clng.hh language/close.hh language/cls.hh language/color.hh language/com.hh language/commands.hh language/cos.hh language/cosh.hh language/csng.hh language/csrlin.hh language/cvd.hh language/cvi.hh language/cvl.hh language/cvs.hh language/dates.hh language/defseg.hh language/display.hh language/dontblend.hh language/draw.hh language/end.hh language/environs.hh language/erl.hh language/err.hh language/error.hh language/exp2.hh language/exp.hh language/field.hh language/fileattr.hh language/files.hh language/fix.hh language/freefile.hh language/fre.hh language/get.hh language/gosub.hh language/hexs.hh language/inkeys.hh language/inp.hh language/inputs.hh language/instr.hh language/int.hh language/keydown.hh language/key.hh language/kill.hh language/lcases.hh language/lefts.hh language/len.hh language/line.hh language/locate.hh language/loc.hh language/lof.hh language/log10.hh language/log2.hh language/log.hh language/lpos.hh language/lset.hh language/ltrims.hh language/mids.hh language/mkdir.hh language/mkds.hh language/mkis.hh language/mkls.hh language/mkss.hh language/newimage.hh language/noise.hh language/octs.hh language/open.hh language/out.hh language/paint.hh language/palette.hh language/peek.hh language/pen.hh language/play.hh language/pmap.hh language/point.hh language/poke.hh language/pos.hh language/preset.hh language/pset.hh language/put.hh language/randomize.hh language/read.hh language/restore.hh language/resume.hh language/return.hh language/rights.hh language/rmdir.hh language/rnd.hh language/rset.hh language/rtrims.hh language/screen.hh language/seek.hh language/sgn.hh language/shell.hh language/sin.hh language/sinh.hh language/sleep.hh language/sndbal.hh language/sndclose.hh language/sndcopy.hh language/sndopen.hh language/sndpaused.hh language/sndpause.hh language/sndplaycopy.hh language/sndplay.hh language/sndplaying.hh language/sndrate.hh language/sndrawdone.hh language/sndraw.hh language/sndrawlen.hh language/sndrawopen.hh language/sndstop.hh language/sound.hh language/spaces.hh language/sqrt.hh language/stop.hh language/strig.hh language/strings.hh language/strs.hh language/swap.hh language/system.hh language/tan.hh language/tanh.hh language/timer.hh language/times.hh language/ucases.hh language/val.hh language/varptr.hh language/varptrs.hh language/varseg.hh language/view.hh language/wait.hh language/width.hh language/window.hh



ARCHFILES=\
	main.cc \
	printf.cc printf.hh \
	parser.cc parser.hh \
	parser_lexiterator.hh \
	 parser_framework.hh \
	 parser_meat.hh \
	 parser_operators.hh \
	 parser_clike.hh \
	  parser_clike_if.hh \
	  parser_clike_case.hh \
	  parser_clike_repeat.hh \
	  parser_clike_doforwhile.hh \
	 parser_lambda.hh \
	 parser_nonterminal.hh \
	binding.cc binding.hh \
	symtables.hh \
	lexer.cc lexer.hh lexer.cc.re \
	tokens.cc tokens.hh \
	types.cc types.hh \
	util.cc util.hh \
	\
	expr.cc expr.hh \
	compile.cc compile.hh \
	typenameof.hh \
	stmt.cc stmt.hh \
	dprintf.cc dprintf.hh \
	tristate blocksetting \
	\
	data/stmt_parser.hh data/func_parser.hh \
	data/lexlist.inc data/lexpairs.inc \
	data/lexnames.inc data/lextokens.inc \
	data/libpieces.cc data/libpieces.hh \
	data/library.hh data/nonstatements.hh \
	parse_language_data.cc \
	$(MACRO_FILES) $(LANGUAGE_FILES) \
	\
	doc/Statements.txt \
	doc/ToFigureOut.txt \
	doc/ArrayTypes.txt \
	doc/VarTypes.txt \
	doc/PrintAndUsing.txt \
	doc/DataAndRead.txt \
	doc/SourceLayout.txt \
	doc/Gosub.txt \
	doc/Error.txt \
	doc/Parser.txt \
	doc/VarNames.txt \
	obsolete/parser-spirit.cc \
	obsolete/parser-custom.cc \
	obsolete/qb.y \
	obsolete/qb.l \
	\
	Makefile.sets \
        progdesc.php COPYING

ARCHDIR=archives/
ARCHNAME=qbc-$(VERSION)

CPPFLAGS += -fPIC

CPPFLAGS   += `sdl-config --cflags`
LIB_LDLIBS += `sdl-config --libs` -lslang

CXXFLAGS += -g
CPPFLAGS += -std=c++11
CXXFLAGS += -ffunction-sections

AR = ar

OBJS = \
	lexer.o parser.o expr.o binding.o \
	tokens.o stmt.o compile.o \
	dprintf.o types.o main.o util.o printf.o \
	libpieces.o

qbc: $(OBJS)
	$(CXX) $(CPPDEBUG) -o $@ $^                   $(LDFLAGS) $(LDLIBS)

lexer.cc: lexer.cc.re
	re2c -d -o "$@".tmp "$<"
	sed -i 's/$@.tmp/$@/g' "$@".tmp
	- rm -f "$@"
	mv -f "$@".tmp "$@"
	chmod -w "$@"

lexer.dot: lexer.cc.re
	re2c -D -o "$@" "$<"

libpieces.o: data/libpieces.cc data/libpieces.hh
	$(CXX) -c -o $@ $< $(CXXFLAGS) $(CPPFLAGS) $(CPPDEBUG)

parse_language_base: parse_language_base.cc printf.o
	$(CXX) $(CPPDEBUG) -o $@ $^ $(CXXFLAGS) $(CPPFLAGS)

remake_data: parse_language_base $(MACRO_FILES) $(LANGUAGE_FILES)
	./"$<" $(MACRO_FILES) $(LANGUAGE_FILES)

clean:
	rm -f $(OBJS)
	rm -f $(LIBOBJS)
distclean: clean
	rm -f *~ core
realclean: distclean

include depfun.mak


FORCE: ;
.PHONY:
	clean distclean realclean
