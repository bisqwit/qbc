DEFINT A-Z
SCREEN 13

OPTION BASE 1
CONST XStep = 1
CONST YStep = 1
CONST MaxX = 128
CONST MaxY = 128
CONST RInc = (780 \ MaxX) * XStep
CONST IInc = (1024 \ MaxY) * YStep

DIM Area(MaxX, MaxY)

y = 1
yp = -512
DO
  LOCATE , 1: PRINT y * 100 \ MaxY; "% completed...";
  x = 1
  xp = -540
  DO
    x0 = 0
    y0 = 0
    cx = 0
    DO
      cx = cx + 1
      IF cx = 16 THEN EXIT DO
                     
      tp = (CLNG(x0) * CLNG(x0)) \ 128 - (CLNG(y0) * CLNG(y0)) \ 128 + xp
      y0 = (CLNG(y0) * CLNG(x0)) \ 64 + yp
      x0 = tp
    LOOP UNTIL CLNG(y0) * CLNG(y0) + CLNG(x0) * CLNG(x0) > 100000
    Area(x, y) = cx
    x = x + XStep
    xp = xp + RInc
  LOOP WHILE x < MaxX
  y = y + YStep
  yp = yp + IInc
LOOP WHILE y < MaxY

FOR y = 1 TO MaxY
  FOR x = 1 TO MaxX

    PSET (x, 50 + y - Area(x, y)), 16 + 15

    LINE (x, 50 + y)-(x, 50 + y - (Area(x, y) - 1)), 16 + 13

    nx = x
    ny = y - Area(x, y)
    c = POINT(nx, 50 + ny) - 1
    IF c < 16 THEN c = 16
    LINE (nx, 50 + y)-(nx, 50 + ny), c



NEXT x, y

