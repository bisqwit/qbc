ARCHFILES=\
		main.cc \
		main.clamp \
		hash.hh \
		range.hh range.tcc \
		rangeset.hh rangeset.tcc
		
constablecom: main.o
	g++ -o $@ $^  -Wall -W -g -O3 -lboost_regex
main.o: main.cc
	g++ -c -o $@ $^  -Wall -W -g -O3

main.cc: main.clamp clamp/clamp
	@rm -f "$@"
	clamp/clamp "$<" "$@"
	chmod -w "$@"

clamp/clamp: FORCE
	- ln -s ../clamp .
	- make -C .. clamp/clamp

FORCE: ;
