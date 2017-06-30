VERSION=0.7.0

include Makefile.sets

all: qbc

MACRO_FILES=\
	$(wildcard macro/*.hh)


LANGUAGE_FILES=\
	$(wildcard language/*.hh)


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
	data/nonstatements.hh \
	parse_language_base.cc \
	$(MACRO_FILES) $(LANGUAGE_FILES) \
	\
	lib/zopfli/blocksplitter.c lib/zopfli/blocksplitter.h \
	lib/zopfli/cache.c lib/zopfli/cache.h \
	lib/zopfli/deflate.c lib/zopfli/deflate.h \
	lib/zopfli/hash.c lib/zopfli/hash.h \
	lib/zopfli/katajainen.c lib/zopfli/katajainen.h \
	lib/zopfli/lz77.c lib/zopfli/lz77.h \
	lib/zopfli/squeeze.c lib/zopfli/squeeze.h \
	lib/zopfli/tree.c lib/zopfli/tree.h \
	lib/zopfli/util.c lib/zopfli/util.h \
	lib/zopfli/zlib_container.c lib/zopfli/zlib_container.h \
	lib/zopfli/zopfli.h \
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
	doc/Streams.txt \
	doc/Consoles.txt \
	doc/ViewAndWindow.txt \
	doc/LanguagePattern.txt \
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
CPPFLAGS += -std=c++1z
CXXFLAGS += -ffunction-sections

AR = ar

OBJS = \
	lexer.o parser.o expr.o binding.o \
	tokens.o stmt.o compile.o \
	dprintf.o types.o main.o util.o printf.o \
	libpieces.o

ZOPFLI_OBJS=lib/zopfli/cache.o lib/zopfli/blocksplitter.o \
            lib/zopfli/deflate.o \
            lib/zopfli/hash.o lib/zopfli/katajainen.o \
            lib/zopfli/lz77.o lib/zopfli/squeeze.o \
            lib/zopfli/tree.o lib/zopfli/util.o \
            lib/zopfli/zlib_container.o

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

libpieces.o: data/libpieces.cc data/libpieces.hh gunzip.hh
	$(CXX) -c -o $@ $< $(CXXFLAGS) $(CPPFLAGS) $(CPPDEBUG)

parse_language_base: parse_language_base.cc printf.o $(ZOPFLI_OBJS)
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
