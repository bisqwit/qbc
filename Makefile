VERSION=0.0.2

include Makefile.sets

all: qb

MC_OBJS = mc_s.o
QB_OBJS = qb_s.o

ARCHFILES=mc.c qb.syn mc.h mc.syn mc_s.c mc_k.c
ARCHDIR=archives/
ARCHNAME=qbc-$(VERSION)

mc_s.c: mc.c mc_k.c	
	(grep 'S_.*(void' mc_k.c|sed 's/{.*/;/';echo;\
	 cat mc.c mc_k.c) >$@
qb_s.cc: mc.c qb_k.c
	(echo '#include <string>';\
	 grep 'S_.*(void' qb_k.c|sed 's/{.*/;/';echo;\
	 cat mc.c qb_k.c) >$@

mc_k.c: mc.syn ./mc
	./mc mc.syn $@
qb_k.c: qb.syn ./mc
	./mc qb.syn $@

mc: $(MC_OBJS)
	$(CC) $(LDFLAGS) -o $@ $(MC_OBJS)
qb: $(QB_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $(QB_OBJS)

# This Makefile is quite circular. GNU make gets confused
# and drops this rule. This must be specified by hand
# therefore.
mc_s.o: mc_s.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ -c mc_s.c
clean:
	rm -f mc_s.c mc *.o
distclean: clean
	rm -f *~ core
realclean: distclean

include depfun.mak
