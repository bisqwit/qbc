rem k$="kissa"

IF LEFT$(l$, 3) = r$ THEN 99
IF MID$(LEFT$(l$, 3), 3,2) = r$ THEN 99

IF MID$(l$, 3,2) = r$ THEN 99
IF LEFT$(MID$(l$, 3,2), 3) = r$ THEN 99


IF a$ = b$ THEN 99
IF a$ < b$ THEN 99
IF a$ > b$ THEN 99
IF a$ <= b$ THEN 99
IF a$ >= b$ THEN 99
IF a$ <> b$ THEN 99

IF a$ < "toka" THEN 99
IF "eka" < b$ THEN 99
IF "eka" < "toka" THEN 99

IF LEFT$(a$,2) < b$ THEN 99
IF LEFT$(a$,2) < "toka" THEN 99

IF a$    < LEFT$(b$,2) THEN 99
IF "eka" < LEFT$(b$,2) THEN 99

IF RIGHT$(a$,2) < b$ THEN 99
IF RIGHT$(a$,2) < "toka" THEN 99

IF a$    < RIGHT$(b$,2) THEN 99
IF "eka" < RIGHT$(b$,2) THEN 99


99
