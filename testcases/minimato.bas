DEFINT A-Z                      'Omitted in JW-BBS-BASIC

'File time: 1995-12-02 21:28

AivanAlku:
    CLEAR , , 256
    RANDOMIZE TIMER
    VIEW PRINT 1 TO 25
    COLOR 7, 0: CLS

    DIM x(1 TO 10, 1 TO 512), y(1 TO 4, 1 TO 512)
    DIM Area(1 TO 80, 1 TO 40)  'Kentt„
    DIM Score(1 TO 10), Length(1 TO 10), Dir(1 TO 10)
    DIM nx, ny, c               'Parameters to Set
    DIM a                       'Muuten vaan laskuri

    GOSUB AskPlayers
   
Alku:
    GOSUB InitPlayers
    GOSUB ClearField
    Num = 1
    GOSUB ArvoNum

    DO
        Ti! = TIMER
       
        y$ = ""
        WHILE (Ti! + .005 > TIMER)
        WEND

        FOR b = 1 TO Maara
            y$ = INKEY$
            SELECT CASE y$
                CASE CHR$(0) + "H": IF Dir(1) <> 1 THEN Dir(1) = 0
                CASE CHR$(0) + "P": IF Dir(1) <> 0 THEN Dir(1) = 1
                CASE CHR$(0) + "K": IF Dir(1) <> 3 THEN Dir(1) = 2
                CASE CHR$(0) + "M": IF Dir(1) <> 2 THEN Dir(1) = 3

                CASE "w", "W": IF Dir(2) <> 1 THEN Dir(2) = 0
                CASE "s", "S": IF Dir(2) <> 0 THEN Dir(2) = 1
                CASE "a", "A": IF Dir(2) <> 3 THEN Dir(2) = 2
                CASE "d", "D": IF Dir(2) <> 2 THEN Dir(2) = 3

                CASE "p", "P": Text$ = "Paused...": GOSUB SpacePause
                CASE CHR$(27): GOTO PlayAgain
            END SELECT
            
            ' Poista vanha piste

            nx = x(b, Length(b)): ny = y(b, Length(b)): c = 1: GOSUB Set
            
            SELECT CASE Dir(b)
                CASE 0: y(b, 1) = y(b, 1) - 1
                CASE 1: y(b, 1) = y(b, 1) + 1
                CASE 2: x(b, 1) = x(b, 1) - 1
                CASE 3: x(b, 1) = x(b, 1) + 1
            END SELECT

            IF x(b, 1) = 80 THEN x(b, 1) = 2
            IF x(b, 1) = 1 THEN x(b, 1) = 79
            IF y(b, 1) = 40 THEN y(b, 1) = 2
            IF y(b, 1) = 1 THEN y(b, 1) = 39

            FOR a = Length(b) TO 2 STEP -1
                x(b, a) = x(b, a - 1)
                y(b, a) = y(b, a - 1)
            NEXT a

            IF Area(x(b, 1), y(b, 1)) <> 1 THEN
              FOR c = 1 TO Maara
                IF c <> b THEN
                  d = 0
                  ' b osui jonnekin, mutta minne?
                  
                  FOR a = 1 TO Length(c)
                    ' Jos b:n pää on siellä missä c:n joku osa on
                    IF x(b, 1) = x(c, a) THEN
                      IF y(b, 1) = y(c, a) THEN
                        ' c leikkautuu osiin
                        Length(c) = a
                        d = 1
                        EXIT FOR
                      END IF
                    END IF
                  NEXT
                  IF d = 1 THEN EXIT FOR
                END IF
              NEXT
              IF d = 0 THEN EXIT DO
            END IF

            ' Piirrä uusi piste
            nx = x(b, 1): ny = y(b, 1): c = 9 + b: GOSUB Set

            IF (nx = NumX) AND ((ny = NumY * 2) OR (ny = NumY * 2 - 1)) THEN GOSUB NewNum
        NEXT

        LOCATE 21, 1: COLOR 15, 0
        FOR b = 1 TO Maara
            COLOR 9 + b, 0
            PRINT USING "Score: \        \  "; LTRIM$(STR$(Score(b)));
        NEXT
    LOOP
    Score(b) = Score(b) - 20
    IF Score(b) < 0 THEN Score(b) = 0
    Text$ = "Pelaaja" + STR$(b) + " kuoli!"
    GOSUB SpacePause
    GOTO Alku

PlayAgain:
    Text$ = "Pelataankos viel„ (Y/N)?"
    GOSUB AskYN

    COLOR 15, 0
    END
   
Set: Area(nx, ny) = c
   rem print ny;nx
    LOCATE 1 + (ny - 1) \ 2, nx
    IF ny MOD 2 = 0 THEN 'Parillinen rivi (2,4,6,...)
        c1 = c
        c2 = Area(nx, ny - 1)
    ELSE    'Pariton rivi (1,3,5,...)
        c1 = Area(nx, ny + 1)
        c2 = c
    END IF
    IF c1 = c2 THEN
        COLOR c1, c2
        PRINT "Û";
    ELSEIF c2 > 7 THEN
        COLOR c2, c1
        PRINT "ß";
    ELSE
        COLOR c1, c2
        PRINT "Ü";
    END IF
RETURN

ClearField:
    VIEW PRINT 2 TO 19
    COLOR 7, 1
    CLS

    VIEW PRINT 1 TO 23          'N„yt”n rivit ovat v„lill„ 1 ja 23

    c = 12

    FOR nx = 2 TO 79
        FOR ny = 2 TO 39
            Area(nx, ny) = 1
        NEXT ny
    NEXT nx

    nx = 1: FOR ny = 1 TO 40: GOSUB Set: NEXT
    nx = 80: FOR ny = 1 TO 40: GOSUB Set: NEXT

    ny = 1: FOR nx = 1 TO 80: GOSUB Set: NEXT
    ny = 40: FOR nx = 1 TO 80: GOSUB Set: NEXT

    SELECT CASE Lev
        CASE 1:                   
            sx = 22: sy = 20: ex = 60: ey = 20: GOSUB MakeLine
        CASE 2:
            sx = 22: sy = 5: ex = 60: ey = 5: GOSUB MakeLine
            sx = 22: sy = 32: ex = 60: ey = 32: GOSUB MakeLine
        CASE 3:
            sx = 22: sy = 5: ex = 60: ey = 5: GOSUB MakeLine
            sx = 22: sy = 32: ex = 60: ey = 32: GOSUB MakeLine
            sx = 40: sy = 6: ex = 40: ey = 31: GOSUB MakeLine
    END SELECT
RETURN

MakeLine:
    IF ey = sy THEN GOSUB HorLine
    IF sx = ex THEN GOSUB VerLine
RETURN

HorLine:
    ny = sy
    FOR nx = sx TO ex
        SELECT CASE (nx - sx) * 8 \ (ex - sx)
            CASE 0, 8: c = 4
            CASE 1, 7: c = 6
            CASE 2, 6: c = 12
            CASE 3, 5: c = 14
            CASE 4: c = 15
        END SELECT
        GOSUB Set
    NEXT
RETURN

VerLine:
    nx = sx
    FOR ny = sy TO ey
        SELECT CASE (ny - sy) * 8 \ (ey - sy)
            CASE 0, 8: c = 4
            CASE 1, 7: c = 6
            CASE 2, 6: c = 12
            CASE 3, 5: c = 14
            CASE 4: c = 15
        END SELECT
        GOSUB Set
    NEXT
RETURN

ArvoNum:
    NumX = INT(RND * 80) + 1: NumY = INT(RND * 20) + 1
    IF Area(NumX, NumY * 2) <> 1 THEN GOTO ArvoNum
    IF Area(NumX, NumY * 2 - 1) <> 1 THEN GOTO ArvoNum
                                                       
    LOCATE NumY, NumX
    COLOR 14, 1
    PRINT LTRIM$(RTRIM$(STR$(Num)));
RETURN

InitPlayers:
    FOR b = 1 TO Maara
        FOR a = 1 TO 3
            SELECT CASE b
                CASE 1:
                    x(b, a) = 3
                    y(b, a) = 3
                    Dir(b) = 3
                CASE 2:
                    x(b, a) = 78
                    y(b, a) = 3
                    Dir(b) = 1
                CASE 3:
                    x(b, a) = 78
                    y(b, a) = 38
                    Dir(b) = 2
                CASE 4:
                    x(b, a) = 3
                    y(b, a) = 38
                    Dir(b) = 0
            END SELECT
        NEXT
        Length(b) = 3
    NEXT
RETURN

SpacePause:
    REDIM Save(7 TO 12, 25 TO 65)
    FOR ny = 7 TO 12
        FOR nx = 25 TO 65
            Save(ny, nx) = SCREEN(ny, nx, 1) * 256 + SCREEN(ny, nx, 0)
        NEXT
        LOCATE ny, 25
        COLOR , 7
        PRINT SPACE$(40);
    NEXT
    FOR ny = 8 TO 11
        LOCATE ny, 26
        COLOR , 4
        PRINT SPACE$(38);
    NEXT
    LOCATE 9, 28
    COLOR 15, 4
    PRINT Text$;
    LOCATE 10, 28
    COLOR 15, 4
    PRINT "Press SPACE to continue";
    DO: LOOP UNTIL INKEY$ = " "
    FOR ny = 7 TO 12
        LOCATE ny, 25
        FOR nx = 25 TO 65
            c1 = (Save(ny, nx) \ 256)
            COLOR c1 AND 15 + 0 * (c1 AND 128) \ 128, (c1 \ 16) AND 7
            PRINT CHR$(Save(ny, nx) AND 255);
        NEXT
    NEXT
RETURN

AskYN:
    REDIM Save(7 TO 11, 25 TO 65)
    FOR ny = 7 TO 11
        FOR nx = 25 TO 65
            Save(ny, nx) = SCREEN(ny, nx, 1) * 256 + SCREEN(ny, nx, 0)
        NEXT
        LOCATE ny, 25
        COLOR , 7
        PRINT SPACE$(40);
    NEXT
    FOR ny = 8 TO 10
        LOCATE ny, 26
        COLOR , 4
        PRINT SPACE$(38);
    NEXT
    LOCATE 9, 28
    COLOR 15, 4
    PRINT Text$;
   
    DO:
        y$ = UCASE$(INKEY$)
    LOOP UNTIL y$ = "Y" OR y$ = "N"

    FOR ny = 7 TO 11
        LOCATE ny, 25
        FOR nx = 25 TO 65
            c1 = (Save(ny, nx) \ 256)
            COLOR c1 AND 15 + 0 * (c1 AND 128) \ 128, (c1 \ 16) AND 7
            PRINT CHR$(Save(ny, nx) AND 255);
        NEXT
    NEXT
    IF y$ = "Y" THEN RETURN AivanAlku
RETURN

AskPlayers:
    Maara = 2
    a$ = "   *     *     *     *     *     *     *     *     *     *     *     *     "
    a = 1
    DO
        COLOR 0
        LOCATE 1, a: PRINT a$;
        LOCATE 24, 7 - a: PRINT a$;
        FOR b = a TO 24 STEP 4
            LOCATE b, 80: PRINT "*";
            LOCATE 25 - b, 1: PRINT "*";
        NEXT

        a = a MOD 6 + 1
        COLOR 4
        LOCATE 1, a: PRINT a$; "  ";
        LOCATE 24, 7 - a: PRINT a$; "  ";
        FOR b = a TO 24 STEP 4
            LOCATE b, 80: PRINT "*";
            LOCATE 25 - b, 1: PRINT "*";
        NEXT

        z! = TIMER
        WHILE TIMER = z! AND y$ <> CHR$(13)
            COLOR 9: LOCATE 9, 50: PRINT "";
            COLOR 15
            LOCATE 10, 20, 0
            PRINT "Kuinka monta pelaajaa (1..4)?";
            COLOR 11: PRINT Maara;
            COLOR 9: LOCATE 11, 50: PRINT "";
            y$ = INKEY$
            IF y$ = "1" THEN
                Maara = 1
            ELSEIF y$ = "2" THEN
                Maara = 2
            ELSEIF y$ = "3" THEN
                Maara = 3
            ELSEIF y$ = "4" THEN
                Maara = 4
            ELSEIF y$ = CHR$(0) + "H" THEN
                IF Maara > 1 THEN Maara = Maara - 1
            ELSEIF y$ = CHR$(0) + "P" THEN
                IF Maara < 4 THEN Maara = Maara + 1
            END IF
        WEND
    LOOP UNTIL y$ = CHR$(13)

    COLOR 7, 0: CLS
    Lev = 0: COLOR 15, 0
    LOCATE 21, 70: PRINT USING "Level#####"; Lev;
RETURN

NewNum:
    Num = Num + 1
    Score(b) = Score(b) + Num
    FOR a = Length(b) TO Length(b) + Num
      x(b, a) = x(b, Length(b))
      y(b, a) = y(b, Length(b))
    NEXT
    Length(b) = Length(b) + Num
    IF Num = 10 THEN Lev = Lev + 1: GOTO Alku
    GOSUB ArvoNum
RETURN

