CC=gcc
CXX=g++
CFLAGS=-pedantic -O2
CXXFLAGS=-pedantic -O2
CPPFLAGS=-Wall -W -g
LDFLAGS=

all: mc qb

mc_s.c: mc.c mc_k.c	
	(grep 'S_.*(void' mc_k.c|sed 's/{.*/;/';echo;\
	 cat mc.c mc_k.c) >$@

mc_k.c: mc.syn ./mc
	./mc mc.syn $@

mc: mc_s.o
	$(CC) $(LDFLAGS) $< -o $@

mc_s.o: mc_s.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ -c mc_s.c

clean:
	rm -f mc_s.c mc *.o
		
distclean: clean
	rm -f *~ core
	
realclean: distclean


qb_s.cc: mc.c qb_k.c
	(echo '#include <string>';\
	 grep 'S_.*(void' qb_k.c|sed 's/{.*/;/';echo;\
	 cat mc.c qb_k.c) >$@

qb_k.c: qb.syn ./mc
	./mc qb.syn $@

qb: qb_s.o
	$(CXX) $(LDFLAGS) $< -o $@

qb_s.o: qb_s.cc

ARCHFILES=mc.c qb.syn mc.h mc.syn mc_s.c mc_k.c
ARCHDIR=archives/
ARCHNAME=qbc-0.0.0

include depfun.mak
