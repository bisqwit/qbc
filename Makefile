VERSION=0.8.1

include Makefile.sets

all: qbc

MACRO_FILES=\
	$(wildcard macro/*.hh)


LANGUAGE_FILES=\
	$(wildcard language/*.hh)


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
	dprintf.cc dprintf.hh format.hh \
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
	lib/zopfli/src/zopfli/blocksplitter.c lib/zopfli/src/zopfli/blocksplitter.h \
	lib/zopfli/src/zopfli/cache.c lib/zopfli/src/zopfli/cache.h \
	lib/zopfli/src/zopfli/deflate.c lib/zopfli/src/zopfli/deflate.h \
	lib/zopfli/src/zopfli/hash.c lib/zopfli/src/zopfli/hash.h \
	lib/zopfli/src/zopfli/katajainen.c lib/zopfli/src/zopfli/katajainen.h \
	lib/zopfli/src/zopfli/lz77.c lib/zopfli/src/zopfli/lz77.h \
	lib/zopfli/src/zopfli/squeeze.c lib/zopfli/src/zopfli/squeeze.h \
	lib/zopfli/src/zopfli/tree.c lib/zopfli/src/zopfli/tree.h \
	lib/zopfli/src/zopfli/util.c lib/zopfli/src/zopfli/util.h \
	lib/zopfli/src/zopfli/zlib_container.c lib/zopfli/src/zopfli/zlib_container.h \
	lib/zopfli/src/zopfli/zopfli.h \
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

CXXFLAGS += -g
CPPFLAGS += -std=c++26
CXXFLAGS += -ffunction-sections
# Constant folding and literal emission must recognize NaNs and infinities
# even with the default -Ofast build.
compile.o expr.o: CXXFLAGS += -fno-finite-math-only

AR = ar

OBJS = \
	lexer.o parser.o expr.o binding.o \
	tokens.o stmt.o compile.o \
	dprintf.o types.o main.o util.o \
	libpieces.o

ZOPFLI_OBJS=lib/zopfli/src/zopfli/cache.o lib/zopfli/src/zopfli/blocksplitter.o \
            lib/zopfli/src/zopfli/deflate.o \
            lib/zopfli/src/zopfli/hash.o lib/zopfli/src/zopfli/katajainen.o \
            lib/zopfli/src/zopfli/lz77.o lib/zopfli/src/zopfli/squeeze.o \
            lib/zopfli/src/zopfli/tree.o lib/zopfli/src/zopfli/util.o \
            lib/zopfli/src/zopfli/zlib_container.o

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

parse_language_base: parse_language_base.cc format.hh $(ZOPFLI_OBJS)
	$(CXX) $(CPPDEBUG) -o $@ $< $(ZOPFLI_OBJS) $(CXXFLAGS) $(CPPFLAGS)

# One generator invocation writes the entire set (GNU make 4.3+).
GENERATED = data/lextokens.inc data/lexpairs.inc data/lexlist.inc data/lexnames.inc \
            data/libpieces.cc data/libpieces.hh data/nonstatements.hh \
            data/func_parser.hh data/stmt_parser.hh
$(GENERATED) &: parse_language_base $(MACRO_FILES) $(LANGUAGE_FILES)
	mkdir -p data
	./"$<" $(MACRO_FILES) $(LANGUAGE_FILES)

remake_data: $(GENERATED)

clean:
	rm -f $(OBJS)
	rm -f $(LIBOBJS)
distclean: clean
	rm -f $(GENERATED)
	rm -f *~ core
realclean: distclean

include depfun.mak


FORCE: ;
.PHONY:
	clean distclean realclean
