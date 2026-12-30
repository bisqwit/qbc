'$DYNAMIC
OPTION BASE 0
TYPE subtest
	c as DOUBLE
END TYPE
TYPE test
	a AS INTEGER
	b AS STRING
	c AS subtest
END TYPE

DIM SHARED x AS test, y AS test
DIM array(5), array2(3,5 TO 10) AS test
DIM z AS INTEGER

x = y
x.a = y.a
x.b = y.b
x.c = y.c
x.c.c = y.c.c
array(1) = 3
array2(3,6).b = y.b

REDIM array(3 to 10)


SUB testsub1 STATIC
  a=1
  b=2
END SUB

SUB testsub2a
  DIM a AS SINGLE
  DIM b AS DOUBLE
  SHARED z AS INTEGER
  a=1
  b=2
  x.a=3
  z=10
END SUB

SUB testsub2b
  DIM a AS SINGLE
  STATIC b AS DOUBLE
  a=1
  b=2
  x.b="3"
END SUB
