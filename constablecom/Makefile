VERSION=1.1.0

include Makefile.sets

ARCHDIR=archives/
ARCHNAME=constablecom-$(VERSION)
ARCHFILES=\
	main.cc \
	hash.hh \
	range.hh range.tcc \
	rangeset.hh rangeset.tcc \
        Makefile.sets progdesc.php COPYING
		
CXXFLAGS += -std=c++0x

LDLIBS += -lboost_regex

constablecom: main.o
	$(CXX) -o $@ $<  -Wall $(CXXFLAGS) -g -O3 $(LDLIBS) $(LDFLAGS)

clean:
	rm -f constablecom *.o

include depfun.mak

FORCE: ;
