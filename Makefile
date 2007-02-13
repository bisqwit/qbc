VERSION=0.4.0

include Makefile.sets

all: qb

ARCHFILES=\
	qb.l \
	parser.clamp \
	parser_lexiterator.hh \
	parser.hh \
	 parser_meat.hh \
	 parser_operators.hh \
	 parser_clike.hh \
	  parser_clike_if.hh \
	  parser_clike_case.hh \
	  parser_clike_repeat.hh \
	  parser_clike_doforwhile.hh \
	 parser_lambda.hh \
	 parser_nonterminal.hh \
	binding.clamp binding.hh \
	symtables.cc symtables.hh \
	lexer.hh tokens.cc tokens.hh \
	\
	libdata-expr_numeric.inc \
	libdata-expr_string.inc \
	libdata-stmt-label.inc \
	libdata-stmt-stmt.inc \
	\
	expr.cc expr.hh \
	basfun.cc basfun.hh \
	compile.cc compile.hh \
	stringfun.cc stringfun.hh \
	typenameof.hh \
	stmt.cc stmt.hh \
	hash.hh \
	dprintf.cc dprintf.hh \
	tristate autoptr blocksetting \
	\
	clamp/bisq/clamp.y \
	clamp/bisq/clamp_support.cc \
	clamp/bisq/clamp_support.hh \
	clamp/bisq/clamplex.h \
	clamp/bisq/clamplex.lex \
	clamp/bisq/CodeGen.cc \
	clamp/bisq/CodeGen.hh \
	clamp/bisq/Makefile \
	\
	constablecom/main.clamp \
	constablecom/main.cc \
	constablecom/hash.hh \
	constablecom/range.hh \
	constablecom/range.tcc \
	constablecom/rangeset.hh \
	constablecom/rangeset.tcc \
	\
	qblib/qblib.hh qblib/qblib.cc \
	qblib/data.cc qblib/data.hh \
	qblib/error.cc qblib/error.hh \
	qblib/gosub.cc qblib/gosub.hh \
	qblib/dynarray.hh qblib/dynarray.tcc \
	qblib/magicarray.hh qblib/magicarray.tcc \
	qblib/autoptr.hh \
	qblib/string.hh \
	qblib/stream.hh \
	qblib/exec.hh \
	\
	Makefile.sets \
        progdesc.php COPYING SELVITA

ARCHDIR=archives/
ARCHNAME=qbc-$(VERSION)

CPPDEBUG=-g
OPTIM=-O1

OBJS = \
	qb.lex.o parser.o expr.o binding.o stringfun.o \
	tokens.o stmt.o basfun.o symtables.o compile.o \
	dprintf.o

qb: $(OBJS)
	g++ $(CPPDEBUG) -o $@ $^

parser.cc: parser.clamp clamp/clamp
	@rm -f "$@"
	clamp/clamp "$<" "$@"
	chmod -w "$@"

binding.cc: binding.clamp clamp/clamp
	@rm -f "$@"
	clamp/clamp "$<" "$@"
	chmod -w "$@"

clamp/clamp: FORCE
	make -C clamp/bisq clamp
	ln clamp/bisq/clamp -f clamp/clamp

constablecom/constablecom: FORCE
	make -C constablecom constablecom

qb.lex.cc: qb.l constablecom/constablecom
	flex -s -Cem -o"$@" $<
	- make -C constablecom constablecom
	mv "$@" "$@".tmp && constablecom/constablecom < "$@".tmp > "$@"

clean:
	rm -f qb.tab.o qb.lex.o qb.lex
	rm -f qb.tab.cc qb.tab.h qb.output
	rm -f qb.lex.cc
distclean: clean
	rm -f *~ core
realclean: distclean

include depfun.mak

FORCE: ;
.PHONY:
	clean distclean realclean
