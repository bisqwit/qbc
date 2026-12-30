DECLARE SUB gruu (x$, y$)
DEFSTR A-Z
t$ = "2"
gruu "2", "6"
gruu "3", t$
gruu "4", "3"

SUB gruu (x, y)
        vx%=val(x)
        vy%=val(y)
        ?"x="; vx%;"y=";vy%
        x = "5"
        y = "9"
        'gruu x, y
END SUB

