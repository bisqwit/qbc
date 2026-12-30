DECLARE SUB aa(BYVAL s$)
DECLARE SUB bb(s$)
DECLARE SUB cc(s$)

aa "test"
bb "test"
cc "test"
aa x$
bb x$
cc x$
aa (x$)
bb (x$)
cc (x$)

SUB aa(BYVAL s$)
  s$=""
END SUB

SUB bb(s$)
  s$=""
END SUB

SUB cc(s$)
END SUB
