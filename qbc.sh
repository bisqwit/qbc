qbcdir=/home/bisqwit/src/qbc

$qbcdir/qb \
	-I$qbcdir \
	-L$qbcdir/qblib \
	-g \
	-Wall \
	$*
