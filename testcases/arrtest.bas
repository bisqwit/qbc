defint p

DECLARE SUB gruu (arr!())
OPTION BASE 1
'$DYNAMIC
DIM a(10, 5)

gruu a()
CALL gruu( a() )

p=1
PRINT LBOUND(a, 1), UBOUND(a, p)
PRINT LBOUND(a, 3), UBOUND(a, 3)

REM $STATIC
SUB gruu (arr())
        arr(3, 4, 0) = 5
        REDIM arr(20, 50, 90)
END SUB

