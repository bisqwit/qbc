VERSION=0.7.0

include Makefile.sets

all: qb qbc/libqblib.so qbc/libqblib.a

ARCHFILES=\
	main.cc \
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
	symtables.cc symtables.hh \
	lexer.cc lexer.hh \
	tokens.cc tokens.hh \
	types.cc types.hh \
	util.cc util.hh \
	\
	libdata-expr_numeric.inc \
	libdata-expr_string.inc \
	libdata-stmt-label.inc \
	libdata-stmt-stmt.inc \
	\
	expr.cc expr.hh \
	compile.cc compile.hh \
	typenameof.hh \
	stmt.cc stmt.hh \
	dprintf.cc dprintf.hh \
	tristate blocksetting \
	\
	qbc/mids.cc \
	qbc/rights.cc \
	qbc/lefts.cc \
	qbc/ltrims.cc \
	qbc/rtrims.cc \
	qbc/lcases.cc \
	qbc/ucases.cc \
	qbc/asc_stmt.cc \
	qbc/ascmid.cc \
	qbc/instr.cc \
	qbc/asc.cc \
	qbc/strings.cc \
	qbc/spaces.cc \
	qbc/chrs.cc \
	qbc/hexs.cc \
	qbc/octs.cc \
	qbc/bins.cc \
	qbc/strs.cc \
	qbc/varptr.cc \
	qbc/lset.cc \
	qbc/rset.cc \
	qbc/qblib.hh qbc/qblib.cc \
	qbc/data.cc qbc/data.hh \
	qbc/error.cc qbc/error.hh \
	qbc/exec.cc qbc/exec.hh \
	qbc/ioemu.cc qbc/ioemu.hh \
	qbc/gosub.cc qbc/gosub.hh \
	qbc/gfx.cc qbc/gfx.hh qbc/gfx.tcc \
	qbc/dynarray.hh \
	qbc/magicarray.hh \
	qbc/rand.cc qbc/rand.hh \
	qbc/time.cc qbc/time.hh \
	qbc/play.cc qbc/play.hh \
	qbc/math.hh \
	qbc/events.cc qbc/events.hh \
	qbc/types.hh \
	qbc/string.hh \
	qbc/stream.cc qbc/stream.hh \
	qbc/print.cc \
	qbc/printusing.cc \
	qbc/input.cc qbc/input.hh \
	qbc/gfx_api.hh \
	qbc/gfx_term.cc qbc/gfx_term.hh \
	qbc/gfx_gfx.cc qbc/gfx_gfx.hh \
	qbc/depfun.mak \
	\
	qbc/dbopl.cpp qbc/dbopl.h \
	qbc/likely.hh qbc/bittypes.hh \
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

CPPFLAGS += -Iqbc -I.

CPPFLAGS += -DHAS_YM3812=1
CPPFLAGS += -DHAS_Y8950=0
CPPFLAGS += -DHAS_YM3526=0

CPPFLAGS   += `sdl-config --cflags`
LIB_LDLIBS += `sdl-config --libs` -lslang

CXXFLAGS += -g
CPPFLAGS += -std=c++11
CXXFLAGS += -ffunction-sections

AR = ar

OBJS = \
	lexer.o parser.o expr.o binding.o \
	tokens.o stmt.o symtables.o compile.o \
	dprintf.o types.o main.o util.o

LIBOBJS = \
	qbc/mids.o \
	qbc/rights.o \
	qbc/lefts.o \
	qbc/ltrims.o \
	qbc/rtrims.o \
	qbc/lcases.o \
	qbc/ucases.o \
	qbc/asc_stmt.o \
	qbc/ascmid.o \
	qbc/instr.o \
	qbc/asc.o \
	qbc/strings.o \
	qbc/spaces.o \
	qbc/chrs.o \
	qbc/hexs.o \
	qbc/octs.o \
	qbc/bins.o \
	qbc/strs.o \
	qbc/lset.o \
	qbc/rset.o \
	qbc/data.o \
	qbc/error.o \
	qbc/exec.o \
	qbc/ioemu.o \
	qbc/gfx.o \
	qbc/gfx_term.o \
	qbc/gfx_gfx.o \
	qbc/gosub.o \
	qbc/input.o \
	qbc/play.o \
	qbc/print.o \
	qbc/printusing.o \
	qbc/qblib.o \
	qbc/rand.o \
	qbc/stream.o \
	qbc/time.o \
	qbc/dbopl.o \
	qbc/Blip_Buffer.o \
	qbc/events.o \
	qbc/varptr.o

qb: $(OBJS)
	$(CXX) $(CPPDEBUG) -o $@ $^                   $(LDFLAGS) $(LDLIBS)

qbc/libqblib.so: $(LIBOBJS)
	$(CXX) -shared -o $@ $(LIBOBJS) $(LIB_LDLIBS) $(LDFLAGS)

qbc/libqblib.a: $(LIBOBJS)
	$(AR) -rc $@ $^

lexer.cc: lexer.cc.re
	re2c -b -c -d -o "$@".tmp "$<"
	sed -i 's/$@.tmp/$@/g' "$@".tmp
	- rm -f "$@"
	mv -f "$@".tmp "$@"
	chmod -w "$@"

lexer.dot: lexer.cc.re
	re2c -D -c -o "$@" "$<"

clean:
	rm -f $(OBJS)
	rm -f $(LIBOBJS)
distclean: clean
	rm -f *~ core
realclean: distclean

include depfun.mak


qbc/.depend: FORCE
	@$(MAKE) -C qbc -fdepfun.mak dep CXXFLAGS="$(CXXFLAGS)" CPPFLAGS="$(CPPFLAGS)"
include qbc/.depend

FORCE: ;
.PHONY:
	clean distclean realclean
