VERSION=0.7.0

include Makefile.sets

all: qb qbc/libqblib.so qbc/libqblib.a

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
	symtables.cc symtables.hh \
	lexer.cc lexer.hh lexer.cc.re \
	tokens.cc tokens.hh \
	types.cc types.hh \
	util.cc util.hh \
	\
	libdata-expr_numeric.inc \
	libdata-expr_string.inc \
	libdata-stmt-label.inc \
	libdata-stmt-stmt.inc \
	libdata-common.inc \
	\
	expr.cc expr.hh \
	compile.cc compile.hh \
	typenameof.hh \
	stmt.cc stmt.hh \
	dprintf.cc dprintf.hh \
	tristate blocksetting \
	\
	qbc/qblib.hh \
	qbc/error.cc qbc/error.hh \
	qbc/exec.cc qbc/exec.hh \
	qbc/ioemu.cc qbc/ioemu.hh \
	qbc/gosub.cc qbc/gosub.hh \
	qbc/gfx.cc qbc/gfx.hh qbc/gfx.tcc \
	qbc/play.cc qbc/play.hh \
	qbc/events.cc qbc/events.hh \
	qbc/types.hh \
	qbc/gfx_api.hh \
	qbc/gfx_term.cc qbc/gfx_term.hh \
	qbc/gfx_gfx.cc qbc/gfx_gfx.hh \
	qbc/dbopl.cpp qbc/dbopl.h \
	qbc/likely.hh qbc/bittypes.hh \
	qbc/Blip_Buffer.cpp qbc/Blip_Buffer.h \
	qbc/depfun.mak \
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
	dprintf.o types.o main.o util.o printf.o

LIBOBJS = \
	qbc/error.o \
	qbc/exec.o \
	qbc/ioemu.o \
	qbc/gfx.o \
	qbc/gfx_term.o \
	qbc/gfx_gfx.o \
	qbc/gosub.o \
	qbc/play.o \
	qbc/dbopl.o \
	qbc/Blip_Buffer.o \
	qbc/events.o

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
