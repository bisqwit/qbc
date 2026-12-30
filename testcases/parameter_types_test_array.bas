DECLARE SUB aa(BYVAL s())
DECLARE SUB bb(s())
DECLARE SUB cc(s())

DIM x(4)

aa x()
bb x()
cc x()

SUB aa(BYVAL s())
  s(0)=0
END SUB

SUB bb(s())
  s(0)=0
END SUB

SUB cc(s())
END SUB
