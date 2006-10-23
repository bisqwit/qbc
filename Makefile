VERSION=0.3.0

include Makefile.sets

all: qb

ARCHFILES=\
	qb.l \
	parser.cc \
	parser_lexiterator.hh \
	parser.hh \
	 parser_meat.hh \
	 parser_operators.hh \
	 parser_clike.hh \
	  parser_clike_if.hh \
	  parser_clike_case.hh \
	  parser_clike_repeat.hh \
	  parser_clike_doforwhile.hh \
	 parser_nonterminal.hh \
	binding.cc binding.hh \
	lexer.hh tokens.cc tokens.hh \
	expr.cc expr.hh \
	stringfun.cc stringfun.hh \
	typenameof.hh \
	stmt.cc stmt.hh \
	tristate autoptr \
	\
	Makefile.sets \
        progdesc.php COPYING SELVITA

ARCHDIR=archives/
ARCHNAME=qbc-$(VERSION)

CPPDEBUG=-g
OPTIM=-O3

OBJS = qb.lex.o parser.o expr.o binding.o stringfun.o tokens.o stmt.o

qb: $(OBJS)
	g++ -o $@ $^

#qb.tab.cc qb.tab.h qb.output: qb.y
#	bison -dv $< \
#	&& sed 's/qb\.tab\.c/$@/g' < qb.tab.c > qb.tab.cc \
#	&& rm -f qb.tab.c
#	@echo $@ created

qb.lex.cc: qb.l
	flex -s -Cm -o$@ $<
	#flex -o$@ $<

#bisqdiary: qb.y qb.l
#	cp -fp qb.y /WWW/diary/bd-`date +%Y-%m-%d`-qb.y.txt
#	cp -fp qb.l /WWW/diary/bd-`date +%Y-%m-%d`-qb.l.txt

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
