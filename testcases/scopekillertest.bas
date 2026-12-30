DECLARE SUB sub1()
DECLARE SUB sub2()

ON ERROR GOTO handle

?"Entering sub" : STOP

sub1

rem error 5

?"Exiting sub" : STOP
error 7

backmain:
?"Back in main" : STOP
END

handle:
	?"Ignoring error";STR$(ERR);" from line ";LTRIM$(STR$(ERL))
	STOP
	RESUME backmain
	rem resume next

SUB sub1
   ?"In sub1..." : STOP

   sub2

   ?"Still in sub1?" : STOP
END SUB

SUB sub2
   a% = 1
   b$ = "kissa"
   
   ?"In sub2..." : STOP
   
   ERROR 5
   
   ?"Still in sub2?" : STOP
   
END SUB
