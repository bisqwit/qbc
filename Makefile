VERSION=0.1.0

include Makefile.sets

all: qb.tab.c

ARCHFILES=qb.y Makefile.sets
ARCHDIR=archives/
ARCHNAME=qbc-$(VERSION)

OBJS=

qb: $(OBJS)
	gcc -o $@ $^

qb.tab.c: qb.y
	bison -v $<

clean:
	rm -f $(OBJS) qb
distclean: clean
	rm -f *~ core
realclean: distclean

include depfun.mak
