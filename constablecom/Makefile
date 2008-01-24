VERSION=1.0.0

include Makefile.sets

ARCHDIR=archives/
ARCHNAME=constablecom-$(VERSION)
ARCHFILES=\
	main.cc \
	main.clamp \
	hash.hh \
	range.hh range.tcc \
	rangeset.hh rangeset.tcc \
        clamp/bisq/clamp.y \
        clamp/bisq/clamp_support.cc \
        clamp/bisq/clamp_support.hh \
        clamp/bisq/clamplex.h \
        clamp/bisq/clamplex.lex \
        clamp/bisq/CodeGen.cc \
        clamp/bisq/CodeGen.hh \
        clamp/bisq/Makefile \
        clamp/bisq/index.html \
        clamp/bisq/readme.txt \
        Makefile.sets progdesc.php COPYING
		
constablecom: main.o
	g++ -o $@ $<  -Wall -W -g -O3 -lboost_regex

main.cc: main.clamp clamp/clamp
	@rm -f "$@"
	clamp/clamp "$<" "$@"
	chmod -w "$@"

clamp/clamp: FORCE
	- ln -s ../clamp .
	make -C clamp/bisq clamp
	ln clamp/bisq/clamp -f clamp/clamp

clean:
	rm -f constablecom *.o
	make -C clamp/bisq clean

include depfun.mak

FORCE: ;
