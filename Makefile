CC=gcc
CXX=g++
CFLAGS=-pedantic -O2
CXXFLAGS=-pedantic -O2
CPPFLAGS=-Wall -W -g
LDFLAGS=

all: qb

MC_OBJS = mc_s.o
QB_OBJS = qb_s.o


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

#mc_s.o: mc_s.c
#	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ -c mc_s.c

clean:
	rm -f mc_s.c mc *.o
		
distclean: clean
	rm -f *~ core
	
realclean: distclean

ARCHFILES=mc.c qb.syn mc.h mc.syn mc_s.c mc_k.c
ARCHDIR=archives/
ARCHNAME=qbc-0.0.1

include depfun.mak
