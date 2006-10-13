VERSION=0.2.3

include Makefile.sets

all: qb

ARCHFILES=\
	qb.y qb.l \
	binding.cc binding.hh \
	expr.cc expr.hh \
	stringfun.cc stringfun.hh \
	casevalue.hh \
	dimdef.hh \
	stmt.hh \
	\
	Makefile.sets \
        progdesc.php COPYING SELVITA

ARCHDIR=archives/
ARCHNAME=qbc-$(VERSION)

OBJS = qb.lex.o qb.tab.o expr.o binding.o stringfun.o

qb: $(OBJS)
	g++ -o $@ $^

qb.tab.cc qb.tab.h qb.output: qb.y
	bison -dv $< \
	&& sed 's/qb\.tab\.c/$@/g' < qb.tab.c > qb.tab.cc \
	&& rm -f qb.tab.c
	@echo $@ created
qb.lex.cc: qb.l
	flex -s -Cm -o$@ $<
	#flex -o$@ $<

bisqdiary: qb.y qb.l
	cp -fp qb.y /WWW/diary/bd-`date +%Y-%m-%d`-qb.y.txt
	cp -fp qb.l /WWW/diary/bd-`date +%Y-%m-%d`-qb.l.txt

clean:
	rm -f qb.tab.o qb.lex.o qb.lex
	rm -f qb.tab.cc qb.tab.h qb.output
	rm -f qb.lex.cc
distclean: clean
	rm -f *~ core
realclean: distclean

include depfun.mak
