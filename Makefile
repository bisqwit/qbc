VERSION=0.7.0

include Makefile.sets

all: qb qblib/libqblib.so qblib/libqblib.a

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
	\
	libdata-expr_numeric.inc \
	libdata-expr_string.inc \
	libdata-stmt-label.inc \
	libdata-stmt-stmt.inc \
	\
	expr.cc expr.hh \
	basfun.cc basfun.hh error.hh \
	compile.cc compile.hh \
	stringfun.cc stringfun.hh \
	typenameof.hh \
	stmt.cc stmt.hh \
	dprintf.cc dprintf.hh \
	tristate blocksetting \
	\
	qblib/qblib.hh qblib/qblib.cc \
	qblib/data.cc qblib/data.hh \
	qblib/error.cc qblib/error.hh \
	qblib/exec.cc qblib/exec.hh \
	qblib/ioemu.cc qblib/ioemu.hh \
	qblib/gosub.cc qblib/gosub.hh \
	qblib/gfx.cc qblib/gfx.hh qblib/gfx.tcc \
	qblib/dynarray.hh \
	qblib/magicarray.hh \
	qblib/bstringfun.cc qblib/bstringfun.hh \
	qblib/rand.cc qblib/rand.hh \
	qblib/time.cc qblib/time.hh \
	qblib/play.cc qblib/play.hh \
	qblib/math.cc qblib/math.hh \
	qblib/events.cc qblib/events.hh \
	qblib/types.hh \
	qblib/string.hh \
	qblib/stream.cc qblib/stream.hh \
	qblib/numconv.cc qblib/numconv.hh \
	qblib/print.cc \
	qblib/printusing.cc \
	qblib/input.cc qblib/input.hh \
	qblib/gfx_api.hh \
	qblib/gfx_term.cc qblib/gfx_term.hh \
	qblib/gfx_gfx.cc qblib/gfx_gfx.hh \
	qblib/depfun.mak \
	\
	qblib/basfun.cc qblib/basfun.hh \
	qblib/stringfun.cc qblib/stringfun.hh \
	\
	qblib/fmopl.c qblib/fmopl.h \
	qblib/likely.hh qblib/bittypes.hh \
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

CPPFLAGS += -Iqblib -I.

CPPFLAGS += -DHAS_YM3812=1
CPPFLAGS += -DHAS_Y8950=0
CPPFLAGS += -DHAS_YM3526=0

CPPFLAGS   += `sdl-config --cflags`
LIB_LDLIBS += `sdl-config --libs` -lslang

CXXFLAGS += -g
CPPFLAGS += -std=c++11

AR = ar

OBJS = \
	lexer.o parser.o expr.o binding.o stringfun.o \
	tokens.o stmt.o basfun.o symtables.o compile.o \
	dprintf.o types.o main.o

LIBOBJS = \
	qblib/basfun.o \
	qblib/bstringfun.o \
	qblib/data.o \
	qblib/error.o \
	qblib/exec.o \
	qblib/ioemu.o \
	qblib/gfx.o \
	qblib/gfx_term.o \
	qblib/gfx_gfx.o \
	qblib/gosub.o \
	qblib/input.o \
	qblib/numconv.o \
	qblib/play.o \
	qblib/math.o \
	qblib/print.o \
	qblib/printusing.o \
	qblib/qblib.o \
	qblib/rand.o \
	qblib/stream.o \
	qblib/stringfun.o \
	qblib/time.o \
	qblib/fmopl.o \
	qblib/Blip_Buffer.o \
	qblib/events.o

qb: $(OBJS)
	$(CXX) $(CPPDEBUG) -o $@ $^                   $(LDFLAGS) $(LDLIBS)

qblib/libqblib.so: $(LIBOBJS)
	$(CXX) -shared -o $@ $(LIBOBJS) $(LIB_LDLIBS) $(LDFLAGS)

qblib/libqblib.a: $(LIBOBJS)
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


qblib/.depend: FORCE
	@$(MAKE) -C qblib -fdepfun.mak dep CXXFLAGS="$(CXXFLAGS)" CPPFLAGS="$(CPPFLAGS)"
include qblib/.depend

FORCE: ;
.PHONY:
	clean distclean realclean
