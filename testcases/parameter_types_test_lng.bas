DECLARE SUB aa(BYVAL s&)
DECLARE SUB bb(s&)
DECLARE SUB cc(s&)

aa 155515
bb 155515
cc 155515
aa x&
bb x&
cc x&
aa (x&)
bb (x&)
cc (x&)

SUB aa(BYVAL s&)
  s&=0
END SUB

SUB bb(s&)
  s&=0
END SUB

SUB cc(s&)
END SUB
