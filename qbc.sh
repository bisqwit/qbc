qbcdir=/home/bisqwit/src/qbc
basfile="$1"
cppfile="$(echo "$basfile" | sed 's/\.bas/-bas.cc/')"
exefile="$(echo "$basfile" | sed 's/\.bas//')"

shift

$qbcdir/qb "$basfile" > "$cppfile" || rm -f "$cppfile"
g++ "$cppfile" \
	-std=c++11 -I$qbcdir \
	-L$qbcdir/qblib -Wl,-dn -lqblib -Wl,-dy \
	-g \
	-Wall -Wextra -Wno-missing-field-initializers \
	$(pkg-config sdl --libs) \
	$(pkg-config slang --libs) \
	$*
