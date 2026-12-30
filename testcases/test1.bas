DECLARE SUB testfunc(x() AS ANY)


DIM a(1 TO 10) AS INTEGER
'$MAGICAL
DIM b(1 TO 10, 2 to 3) AS INTEGER

'testfunc a()
testfunc b()


SUB testfunc(x() AS INTEGER)
  'print x(1)
  print x(2,3)
END SUB


