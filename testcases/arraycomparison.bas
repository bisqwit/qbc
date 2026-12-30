DECLARE SUB test (arr() AS ANY)

OPTION BASE 1

DIM a(10)        ' Declares a $STATIC array
REDIM b(50, 20)  ' Declares a $DYNAMIC array

ON ERROR GOTO ignoreerrors

PRINT "a:": test a()
PRINT "b:": test b()

END
?"Huh, END didn't end??"

ignoreerrors:
?"Ignoring error";STR$(ERR);" from line ";LTRIM$(STR$(ERL));CHR$(13)
RESUME NEXT

SUB test (arr())
    ?"X"
    PRINT LBOUND(arr, 1), UBOUND(arr, 1)
    ?"Y"
    PRINT LBOUND(arr, 2), UBOUND(arr, 2)
    ?"Z"
       
    ' The second line of LBOUND and UBOUND will fail
    ' when given an array with single dimension, so
    ' we use ON ERROR to catch and ignore the error.
END SUB
