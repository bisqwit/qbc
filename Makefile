VERSION=0.1.1.2

include Makefile.sets

all: qb.tab.c qb.lex.c qb.lex

ARCHFILES=qb.y qb.l Makefile.sets \
          qb.tab.c qb.tab.h qb.lex.c \
          progdesc.php COPYING
ARCHDIR=archives/
ARCHNAME=qbc-$(VERSION)

OBJS=

qb: $(OBJS)
	gcc -o $@ $^

qb.tab.c qb.tab.h qb.output: qb.y
	bison -dv $<
qb.lex.c: qb.l
	flex -sB -CFe -o$@ $<
	#flex -o$@ $<

qb.lex: qb.lex.o qb.tab.o
	gcc -o $@ $^

bisqdiary: qb.y qb.l
	cp -fp qb.y /WWW/diary/bd-`date +%Y-%m-%d`-qb.y.txt
	cp -fp qb.l /WWW/diary/bd-`date +%Y-%m-%d`-qb.l.txt

clean:
	rm -f $(OBJS) qb
distclean: clean
	rm -f *~ core
realclean: distclean

include depfun.mak
