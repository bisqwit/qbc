'
'      Fore Scriptum: Jos kuva ei n„y kokonaan, niin kokeile QBASIC/H KUMMA
'
'
'
'
'                      Q B A S I C       K U M M A
'
'
'              T„m„ peli on syntynyt er„„n keravalaisen pojan
'
'                  toimesta, kun kaverit niin pyysiv„t.
'
'
'
'
'                              Pelin on tehnyt:
'
'          Ü ÜÜ ÜÜÜ Ü    Ü   Ü Ü   Ü Ü  Ü  Ü ÜÜÜ  Ü Ü   ÜÜ
'          ÛÞÝÞÝÛÜ  Û    ÞÝ ÞÝ Û   Û Û  Û  ÛÞÛ ÛÝÞÝÛÞÝ ÞÝÞÝ
'        Ü ÛÞÝÞÝÛ   Û     ßÛß  Û   Û Û  ÞÝÞÝÞÛ ÛÝÛ   Û ÛßßÛ
'        ßßß ßß ßßß ßßß    ß   ßßß ß ßßß ßß  ßßß ß   ß ß  ß
'
'
'                              Mukana my”s :
'
'               Jouni Karppinen, jonka tekem„st„ pelist„ on
'                 tullut jonkin verran kuvia t„h„n peliin
'
'   J„„skel„iset, joiden tietokoneella on suurin osa t„st„ pelist„ tehty
'
'
'
'
'
'
'
'
'
' Post Scriptum:       Paina F5 alkaaksesi pelata
'                      Paina PgDn tutkiaksesi ohjelmaa.
'                      Paina Alt+F+X menn„ksesi DOSiin
'
'

DECLARE SUB Apua ()
DECLARE SUB Nimi ()
DECLARE SUB Apua2 ()
DECLARE SUB Peli (T!)
DECLARE SUB Lataus ()
DECLARE SUB TeeTaso ()
DECLARE SUB HaeTaso ()
DECLARE SUB Tallennus ()
DECLARE SUB PiirraKuvat ()
DECLARE SUB Editor (Flag!)
DECLARE SUB DelTallennus ()
DECLARE SUB AlustaJoystick ()
DECLARE SUB Tee (x!, y!, Kuva!)
DECLARE SUB TeeSatunnainenTaso ()
DECLARE SUB Teksti (x, y, Text$)
DECLARE SUB LineX (EdiX, EdiY, Maara)
DECLARE SUB LineY (EdiX, EdiY, Maara)
DECLARE SUB Kirjain (x, y, Ch$)
DECLARE FUNCTION PaaseekoLapi! (x!, y!)
DECLARE FUNCTION VoikoKiiveta! (aksa!, yy!)

DIM SHARED TsEdit(16383), Pommi(25), PommiX(25), PommiY(25)
DIM SHARED Pala1(25), Pala2(25), Pala3(25), Pala4(25), Pala9(25), Ala$(25)
DIM SHARED Pala5(25), Pala6(25), Pala7(25), Pala8(25), Pala0(25), VihDead(25)
DIM SHARED Raha1(80), Raha2(25), Tiili(25), Tikas(25), Nasta1(25), KiviY(25)
DIM SHARED Nasta2(25), Nasta3(25), Nasta4(25), Ulos(25), Tele(25), KiviX(25)
DIM SHARED Alue2(44, 24), Alue(44, 24), Ukko(25), Vih1(25), Loppu(25), Ylo$(25)
DIM SHARED Kivi(25), Liaani(25), Lissu(25), Enkku(25), Sisaan(25), VihY(25)
DIM SHARED Pum0(25), Pum1(25), Pum2(25), Pum3(25), Pommi2(25), Oik$(25), Vas$(25)
DIM SHARED Juttu$(22), TeleX(25), TeleY(25), Ts(16383), KiviDead(25)
DIM SHARED Saveja, pois, Sisus, UlosX, UlosY, AlkuX, AlkuY, Kes1, Kes2
DIM SHARED Teles, Kivis, Vihs, Pommis, Joy, Vas, Oik, Yla, Ala, VihX(25)


WIDTH 80, 50
COLOR 0, 5: CLS
COLOR 15, 12
LOCATE 7, 22
PRINT "ÉÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ»": LOCATE 8, 22
PRINT "º     Pelin on tehnyt Joel Yliluoma      º": LOCATE 9, 22
PRINT "º                                        º": LOCATE 10, 22
PRINT "ÈÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ¼": SLEEP 20: l$ = INKEY$: LOCATE 10, 20
PRINT "ÉÍÊÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ» º": LOCATE 11, 20
PRINT "º  Ty”ryhm„ss„ mukana my”s J.Karppinen,  ÌÍ¼": LOCATE 12, 20
PRINT "º S.Ilter, sek„ A.Ponkilainen.           º": LOCATE 13, 20
PRINT "ÈÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ¼": SLEEP 20: l$ = INKEY$: COLOR 7, 12: PLAY "mbt254o3l20bagfedc": LOCATE 7, 22
PRINT "ÉÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ»": LOCATE 8, 22
PRINT "º     Pelin on tehnyt Joel Yliluoma      º": LOCATE 9, 22
PRINT "º                                        º": LOCATE 10, 20
PRINT "ÉÍÊÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ» º": LOCATE 11, 20
PRINT "ÉÍÊÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ» º": LOCATE 11, 20
PRINT "º       Mukana my”s Jouni Karppinen      ÌÍ¼": LOCATE 12, 20
PRINT "º                                        º": LOCATE 13, 20
PRINT "ÈÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ¼": LOCATE 13, 18: COLOR 7, 12
PRINT "ÉÍÊÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ» º": LOCATE 14, 18
PRINT "º    Paina jotain nappia ladataksesi     ÌÍ¼": LOCATE 15, 18
PRINT "º             peli muistiin!             º": LOCATE 16, 18
PRINT "ÈÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ¼": LOCATE 16, 16: VoikoTehdaTasoja$ = INPUT$(1): COLOR 7, 12
PRINT "ÉÍÊÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ» º": LOCATE 17, 16
PRINT "º               Kiitos.                  ÌÍ¼": LOCATE 18, 16
PRINT "º                                        º": LOCATE 19, 16
PRINT "ÈÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ¼"

AlkuTi = TIMER
DO: LOOP UNTIL INT(TIMER - 2) = INT(AlkuTi)

RANDOMIZE TIMER * VAL(DATE$): ON ERROR GOTO Virhe

Aloitus:
OPEN "SAVES.DAT" FOR INPUT AS #1: Saveja = ASC(INPUT$(1, #1)): CLOSE

		PiirraKuvat
		CLS
		PRINT "Onko k„yt”ss„si joysticki„?"
		PRINT ">" + SPACE$(39);
		DO
				SOUND 500, 1: SOUND 200, 2: Joy$ = INPUT$(1)
				Joy$ = UCASE$(Joy$): LOCATE 2, 2: PRINT Joy$
		LOOP UNTIL Joy$ = "K" OR Joy$ = "Y" OR Joy$ = "E" OR Joy$ = "N" OR Joy$ = "J"
		IF Joy$ <> "N" AND Joy$ <> "E" THEN Joy = 1 ELSE Joy = 0
		IF Joy THEN AlustaJoystick

		PRINT "       MENU"
		PRINT "1:    Pelin aloitus"
		PRINT "2:    Pelaa tallennettu taso"
		PRINT "3:    Tee oma taso"
		IF UCASE$(VoikoTehdaTasoja$) = "T" THEN PRINT "8:    Tee pelitaso"
		PRINT "9:    Lopetus"

		DO
				SOUND 50, 1: SOUND 400, 1: SOUND 200, 2
				r$ = INPUT$(1)
		LOOP UNTIL VAL(r$) > 0 AND VAL(r$) < 10

		IF VAL(r$) = 1 THEN Peli (0)
		IF VAL(r$) = 2 THEN Peli (1)
		IF VAL(r$) = 3 THEN Editor (1)
		IF UCASE$(VoikoTehdaTasoja$) = "T" THEN IF VAL(r$) = 8 THEN Editor (0): GOTO Aloitus
		IF VAL(r$) = 9 THEN END

		END
Virhe:
		SELECT CASE ERR
				CASE 5: PLAY "mbt254o3l20bagfedc": COLOR 15: PRINT "Ohjelmassa on bugi -kutsu Joel tai Jouni"; : T$ = INPUT$(1): SCREEN 2: SCREEN 0: END
				CASE 6: PLAY "mbt254o3l20bagfedc": COLOR 15: PRINT "Ohjelmassa on bugi -liian suuri luku": T$ = INPUT$(1)
				CASE 7: PLAY "mbt254l8o3c<a-af+gefdcp4cccc2": COLOR 15: PRINT "Liian v„h„n muistia masiinassa.": T$ = INPUT$(1): SCREEN 2: SCREEN 0: END
				CASE 9: PLAY "mbt254o3l20bagfedc": COLOR 15: PRINT "Ohjelmassa on bugi -taulukko liian pieni": T$ = INPUT$(1): SCREEN 2: SCREEN 0: END
				CASE 18, 19: PLAY "mbt254o3l10cdefgfedc": COLOR 15: PRINT "Ohjelmassa on bugi -virheet ? ": T$ = INPUT$(1): SCREEN 2: SCREEN 0: END
				CASE 52: PLAY "mbt254o3l20bagfedc": COLOR 15: PRINT "Ohjelmassa on bugi -v„„r„ tiedosto": T$ = INPUT$(1): SCREEN 2: SCREEN 0: END
				CASE 53: SOUND 500, 1: SOUND 300, 1: COLOR 15: PRINT "Ei l”ydy": T$ = INPUT$(1)
				CASE 55: PLAY "mbt254o3l20bagfedc": COLOR 15: PRINT "Ohjelmassa on bugi -tiedosto jo auki": T$ = INPUT$(1)
				CASE 58: PLAY "mbt254o3l20bagfedc": COLOR 15: PRINT "Ohjelmassa on bugi -en ymm„rr„ !": T$ = INPUT$(1): SCREEN 2: SCREEN 0: END
				CASE 61: PLAY "mbt254o3l8cccf1": COLOR 15: PRINT "Levytilaa tuhlattu liikaa ! ! !": T$ = INPUT$(1)
				CASE 63: PLAY "mbt254o3l20bagfedc": COLOR 15: PRINT "Teoksia on s„hl„tty -virhe ilmeinen": T$ = INPUT$(1): SCREEN 2: SCREEN 0: END
				CASE 71: PLAY "mbt254l8o3c<a-af+gefdcp4cccc2": COLOR 15: PRINT "Laita disketti paikalleen !": T$ = INPUT$(1)
				CASE 75: PLAY "mbt254l31o3cdefga": COLOR 15: PRINT "Kirjoitussuojaus p„„ll„ !": T$ = INPUT$(1)
				CASE 76: PLAY "mbt254l31o3cdefga": COLOR 15: PRINT "Polkua ei l”ytynyt !": T$ = INPUT$(1)
		END SELECT

		RESUME NEXT
		END

SUB AlustaJoystick
		PRINT : PRINT "V„„nn„ joysticki„ vasempaan"
		PRINT "yl„nurkkaan ja paina nappia."

		WHILE STRIG(1) = 0: WEND: Vas = STICK(0): Yla = STICK(1)
		WHILE STRIG(1) <> 0: WEND
		PRINT : PRINT "V„„nn„ joysticki„ oikeaan"
		PRINT "alanurkaan ja paina nappia."
		WHILE STRIG(1) = 0: WEND: Oik = STICK(0): Ala = STICK(1)
		WHILE STRIG(1) <> 0: WEND
		CLS
END SUB

SUB Apua
		GET (0, 0)-(319, 199), TsEdit
		SHARED EditX, EditY, g, TehdaankoTasoa
ApuaTulee:
		CLS
		PRINT "             Apua"
		PRINT "P : Piikki"
		PRINT "L : L„pip„„sem„t”n (Putki, tiili ym.)"
		PRINT "A : Aarre"
		PRINT "K : Kiivett„v„ (Tikas, Kasvi ym.)"
		PRINT "M : Muut (Pommi, lissu, enkku ym.)"
		PRINT "F1: Apua, t„m„ ruutu"
		PRINT "F2: Infoa pelin tekij„st„": IF TehdaankoTasoa THEN PRINT "^U: Lataa uusi teos" ELSE PRINT "^U: Lataa uusi taso"
		IF TehdaankoTasoa THEN PRINT "^V: Tallenna teoksesi" ELSE PRINT "^V: Tallenna tekem„si taso"
		PRINT "^L: Aseta ukolle loppupaikka"
		PRINT "^A: Aseta ukolle alkupaikka"
		PRINT "S : Joelin v„liaikaisratkaisu"
		IF TehdaankoTasoa THEN PRINT "^T: Tuhoa joskus talletettu teos" ELSE PRINT "^P: Pois editorista"
		IF Joy THEN PRINT "J: Joystickin kytkeminen p„„lle / pois"


		PRINT "Auttoiko apu ? (K/E)"
		DO:  SOUND 1000, .4: SOUND 800, .4: SOUND 400, 1: Autto$ = INPUT$(1): LOOP UNTIL UCASE$(Autto$) = "K" OR UCASE$(Autto$) = "E"
		IF UCASE$(Autto$) <> "K" THEN
				CLS
				LOCATE 1, 1: PRINT "    Apua toimii n„in :"
				PRINT : PRINT " ° : °°°°°°"
				PRINT " ° : °°°°°°°°°°°°°° °°°°°°°°°°°°°°°°°°"
				PRINT " ° : °°°°°"
				PRINT " ° : °°°°°°°°°° °°°°°°°°°°°°°°°°°"
				PRINT " ° : °°°°°°°°°°°°°°°°°°°°°°°°°°°°°"
				PRINT " ° : °°°°°°°°°°°°°°°°°°°°°°"
				PRINT "               "
				PRINT " ÃÄ Painettava  ÃÄ Selitys mit„ tapahtuu"
				PRINT " ÀÄ nappi       ÀÄ nappia painettaessa"
				PRINT : PRINT "Auttoiko viel„k„„n ?"
				DO:  SOUND 1000, .4: SOUND 800, .4: SOUND 400, 1: Autto$ = INPUT$(1): LOOP UNTIL UCASE$(Autto$) = "K" OR UCASE$(Autto$) = "E"
				IF UCASE$(Autto$) <> "K" THEN
						CLS
						LOCATE 1, 1: PRINT "       Apua lis„„ - eri kuvat": PRINT
						PRINT "L„pip„„sem„tt”m„t:"
						LOCATE 4, 1: PRINT "1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16": PRINT "17 18 19 20"
						FOR g = 1 TO 9
								EditY = 24: EditX = g * 16 - 8: Tee EditX, EditY, g
						NEXT
						FOR g = 10 TO 16
								EditY = 24: EditX = g * 24 - 80: Tee EditX, EditY, g
						NEXT
						FOR g = 17 TO 20
								EditY = 32: EditX = g * 24 - 392: Tee EditX, EditY, g
						NEXT
						PRINT : PRINT "Kiivett„v„t :"
						LOCATE 8, 1: PRINT "1 2 3 4 5 6 7 8 9 10"
						FOR h = 1 TO 9
								g = h + 20
								EditY = 56: EditX = h * 16 - 8: Tee EditX, EditY, g
						NEXT
						EditX = 160: g = 30: Tee EditX, EditY, g
						PRINT : PRINT "Arvokkaat :"
						LOCATE 11, 1: PRINT "1 2 3 4 5 6 7 8 9 10"
						FOR h = 1 TO 9
								g = h + 30
								EditY = 80: EditX = h * 16 - 8: Tee EditX, EditY, g
						NEXT
						EditX = 160: g = 40: Tee EditX, EditY, g
						PRINT : PRINT "Piikikk„„t :"
						LOCATE 14, 1: PRINT "1 2 3 4 5 6 7 8 9 10"
						FOR h = 1 TO 9
								g = h + 40
								EditY = 104: EditX = h * 16 - 8: Tee EditX, EditY, g
						NEXT
						EditX = 160: g = 50: Tee EditX, EditY, g

						PRINT : PRINT "Muut erikoiset:"
						LOCATE 17, 1: PRINT "1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16": PRINT "17 18 19 20"
						FOR h = 1 TO 9
								g = h + 100
								EditY = 127: EditX = h * 16 - 8: Tee EditX, EditY, g
						NEXT
						FOR h = 10 TO 16
								g = h + 100
								EditY = 127: EditX = h * 24 - 80: Tee EditX, EditY, g
						NEXT
						FOR h = 17 TO 20
								g = h + 100
								EditY = 135: EditX = h * 24 - 392: Tee EditX, EditY, g
						NEXT

						Autto$ = INPUT$(1)
				END IF
				GOTO ApuaTulee
		END IF
		CLS
		PUT (0, 0), TsEdit
END SUB

SUB Apua2
		GET (0, 0)-(319, 199), TsEdit: CLS

		PRINT "             Apua"
		PRINT "Ukon ohjaaminen :  "; CHR$(26); " Sivuille"
		PRINT "              Yl”s (Vain kiivetess„)"
		PRINT "              Alas (Vain kiivetess„)"
		Valmi$ = INPUT$(1)
		CLS : PUT (0, 0), TsEdit

END SUB

SUB DelTallennus

		SHARED Saveja

		GET (0, 0)-(319, 199), TsEdit: CLS
		LOCATE 1, 1: PRINT "Haluatko tuhota jonkin teoksen ?"
		LOCATE 2, 1: PRINT ">"; SPACE$(39);
		DO
				SOUND 500, 1: SOUND 200, 2: Talle$ = INPUT$(1)
				Talle$ = UCASE$(Talle$): LOCATE 2, 2: PRINT Talle$
		LOOP UNTIL Talle$ = "K" OR Talle$ = "Y" OR Talle$ = "E" OR Talle$ = "N" OR Talle$ = "J"
		IF Talle$ <> "E" AND Talle$ <> "N" THEN
				LOCATE 2, 2: PRINT "Tietenkin!"
				LOCATE 3, 1: PRINT "Jahas. Ja mink„h„n nimisen ?": PRINT STRING$(40, "Í");
				FOR Loataa = 1 TO Saveja
						PRINT " ";
						OPEN "PELISAV" + CHR$(64 + Loataa) + ".DAT" FOR INPUT AS #1
						Mark$ = INPUT$(1, #1)
						WHILE Mark$ <> ""
								PRINT Mark$; : Juttu$(Loataa) = Juttu$(Loataa) + Mark$
								Mark$ = INPUT$(1, #1)
						WEND: PRINT
						CLOSE
				NEXT: PRINT STRING$(40, "Í"); : Vali = 1
				Ink$ = INKEY$
				LOCATE Vali + 4, 1: PRINT "": LOCATE Vali + 4, 40: PRINT "";
				WHILE Ink$ <> CHR$(13)
						SELECT CASE Ink$
								CASE CHR$(0) + "H":
										IF Vali > 1 THEN
												LOCATE Vali + 4, 1: PRINT " ": : : LOCATE Vali + 4, 40: PRINT " ";
												Vali = Vali - 1:
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";
										ELSE
												LOCATE Vali + 4, 1: PRINT " ": : : LOCATE Vali + 4, 40: PRINT " ";
												Vali = Saveja
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";

										END IF
								CASE CHR$(0) + "P":
										IF Vali < Saveja THEN
												LOCATE Vali + 4, 1: PRINT " ": : LOCATE Vali + 4, 40: PRINT " ";
												Vali = Vali + 1
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";
										ELSE
												LOCATE Vali + 4, 1: PRINT " ": : LOCATE Vali + 4, 40: PRINT " ";
												Vali = 1:
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";
										END IF
						END SELECT: Ink$ = INKEY$
				WEND
				LOCATE 2, 1: PRINT "Haluatko todellakin tuhota t„m„n ?"
				LOCATE 3, 1: PRINT ">" + SPACE$(39);
				DO
						SOUND 500, 1: SOUND 200, 2: Talle$ = INPUT$(1)
						Talle$ = UCASE$(Talle$): LOCATE 3, 2: PRINT Talle$
				LOOP UNTIL Talle$ = "K" OR Talle$ = "Y" OR Talle$ = "E" OR Talle$ = "N" OR Talle$ = "J"
				IF Talle$ = "N" OR Talle$ = "E" THEN CLS : PUT (0, 0), TsEdit: EXIT SUB
		ELSE
				CLS : PUT (0, 0), TsEdit: EXIT SUB
		END IF

		LOCATE 1, 1: PRINT "Selv„ . Odota v„h„n aikaa," + SPACE$(15),
		LOCATE 2, 1: PRINT "Tuhous k„ynniss„" + SPACE$(24);

		OPEN "SAVES.DAT" FOR OUTPUT AS #1
		PRINT #1, CHR$(Saveja - 1);
		Saveja = Saveja - 1
		CLOSE
		f$ = "ATTRIB PELISAV" + CHR$(Vali + 64) + ".DAT -R >NUL"
		SHELL f$
		KILL "PELISAV" + CHR$(Vali + 64) + ".DAT"
		LOCATE 1, 1: PRINT "    Tuhottu! Valmis editointiin !    "
		LOCATE 2, 1: PRINT "(P)iikit (L)„piEiP„„st„ (A)arre (S)eis"
		LOCATE 3, 1: PRINT "(K)iivet„Voi (M)uut F1: Apua F2: Nimi"
		LOCATE 25, 1: PRINT "(^A)lku (^L)oppu (^V)almis (^U)usi";


END SUB

SUB Editor (TehdaankoTasoa)
		IF Joy THEN Jou = 1
		CLS

		Sisus = 0
		pois = 0
		Teles = 0
		Kivis = 0
		Vihs = 0
		Pommis = 0


		EditX = 0: EditY = 24: h = 0: g = 101

		PRINT "Odota . . . Tarkistan CopyRightit."

		FOR a = 0 TO 41: FOR b = 0 TO 21: Alue(a, b) = 0: NEXT: NEXT

		LOCATE 1, 1: PRINT "Copyrightit OK.  Valmis editointiin !"
		LOCATE 2, 1: PRINT "(P)iikit (L)„piEiP„„st„ (A)arre (S)eis"
		LOCATE 3, 1: PRINT "(K)iivet„Voi (M)uut F1: Apua (^P)ois"
		IF TehdaankoTasoa THEN LOCATE 3, 1: PRINT "(K)iivet„Voi (M)uut F1: Apua (^T)uhoa"
		LOCATE 25, 1: PRINT "(^A)lku (^L)oppu (^V)almis (^U)usi";
Loopy:

		Kbd$ = INKEY$

		SELECT CASE UCASE$(Kbd$)
				CASE "L": LOCATE 1, 1: INPUT "Mik„ l„pip„„sem„t”n? (Vastaa 1-20)"; Pipe
						IF Pipe > 20 OR Pipe < 1 THEN LOCATE 1, 1: PRINT SPACE$(40); : GOTO ExitCase
						g = Pipe: LOCATE 1, 1: PRINT SPACE$(40);

				CASE "K": LOCATE 1, 1: INPUT "Mik„ kiivett„v„? (Vastaa 1-10)"; Pipe
						IF Pipe > 10 OR Pipe < 1 THEN GOTO ExitCase
						g = Pipe + 20: LOCATE 1, 1: PRINT SPACE$(40);

				CASE "A": LOCATE 1, 1: INPUT "Mik„ aarre? (Vastaa 1-10)"; Pipe
						IF Pipe > 10 OR Pipe < 1 THEN LOCATE 1, 1: PRINT SPACE$(40); : GOTO ExitCase
						g = Pipe + 30: LOCATE 1, 1: PRINT SPACE$(40);

				CASE "P": LOCATE 1, 1: INPUT "Mik„ piikki? (Vastaa 1-10)"; Pipe
						IF Pipe > 10 OR Pipe < 1 THEN LOCATE 1, 1: PRINT SPACE$(40); : GOTO ExitCase
						g = Pipe + 40: LOCATE 1, 1: PRINT SPACE$(40);

				CASE "M": LOCATE 1, 1: INPUT "Mik„ muu? (Vastaa 1-40)"; Pipe
						IF Pipe > 40 OR Pipe < 1 THEN LOCATE 1, 1: PRINT SPACE$(40); : GOTO ExitCase
						g = Pipe + 100: LOCATE 1, 1: PRINT SPACE$(40);

				CASE CHR$(0) + "I": EditY = 24
				CASE CHR$(0) + "G": EditX = 0
				CASE CHR$(0) + "Q": EditY = 184
				CASE CHR$(0) + "O": EditX = 312
				CASE CHR$(0) + ";": Apua
				CASE CHR$(0) + "<": Nimi
				CASE CHR$(0) + "H": IF EditY > 24 THEN EditY = EditY - 8
				CASE CHR$(0) + "P": IF EditY < 184 THEN EditY = EditY + 8
				CASE CHR$(0) + "K": IF EditX > 0 THEN EditX = EditX - 8
				CASE CHR$(0) + "M": IF EditX < 312 THEN EditX = EditX + 8
				CASE "":
						IF Sisus THEN PUT (AlkuX, AlkuY), Sisaan
						IF EditX = 26 * 8 THEN LOCATE 25, 1: PRINT "Alkua ei voi sijoittaa t„h„n.         "; : SLEEP 40: LOCATE 25, 1: PRINT "(^A)lku (^L)oppu (^V)almis (^U)usi";
						AlkuX = EditX: AlkuY = EditY: PUT (AlkuX, AlkuY), Sisaan: Sisus = 1
				CASE "":
						IF pois THEN PUT (UlosX, UlosY), Ulos
						IF EditX = 26 * 8 THEN LOCATE 25, 1: PRINT "Loppua ei voi sijoittaa t„h„n.        "; : SLEEP 40: LOCATE 25, 1: PRINT "(^A)lku (^L)oppu (^V)almis (^U)usi";
						UlosX = EditX: UlosY = EditY: PUT (UlosX, UlosY), Ulos: pois = 1
				CASE " ": h = 1
				CASE "": IF TehdaankoTasoa THEN DelTallennus
				CASE ""
				CASE "J": IF Joy THEN IF Jou = 1 THEN Jou = 0 ELSE Jou = 1
				CASE "": h = 0
				CASE "S": GET (0, 0)-(319, 199), TsEdit: CLS : STOP: PiirraKuvat: PUT (0, 0), TsEdit
		END SELECT
		IF Jou THEN
				IF STICK(0) > Oik - 5 THEN IF EditX < 312 THEN EditX = EditX + 8
				IF STICK(0) < Vas + 5 THEN IF EditX > 0 THEN EditX = EditX - 8
				IF STICK(1) < Yla + 5 THEN IF EditY > 24 THEN EditY = EditY - 8
				IF STICK(1) > Ala - 5 THEN IF EditY < 184 THEN EditY = EditY + 8
				IF STRIG(1) <> 0 THEN h = 1
		END IF

ExitCase:

		IF h = 1 THEN     'Jos painettu Spacea
				h = 0
				IF Alue(EditX / 8, EditY / 8 - 3) = 0 THEN      'Jos paikka on tyhj„,
						Alue(EditX / 8, EditY / 8 - 3) = g          'niin aseta palikka
						Tee EditX, EditY, g                         'ja piirr„ se
						IF Alue(EditX / 8, EditY / 8 - 3) = 105 THEN Teles = Teles + 1
						IF Alue(EditX / 8, EditY / 8 - 3) = 103 THEN Vihs = Vihs + 1
						IF Alue(EditX / 8, EditY / 8 - 3) = 102 THEN Kivis = Kivis + 1
						IF Alue(EditX / 8, EditY / 8 - 3) = 101 THEN Pommis = Pommis + 1
						IF Alue(EditX / 8, EditY / 8 - 3) = 106 THEN Pommis = Pommis + 1
				ELSE                                            'Muuten
						OldG = g
						g = Alue(EditX / 8, EditY / 8 - 3)
						IF g = 105 THEN Teles = Teles - 1
						IF g = 103 THEN Vihs = Vihs - 1
						IF g = 102 THEN Kivis = Kivis - 1
						IF g = 101 THEN Pommis = Pommis - 1
						IF g = 106 THEN Pommis = Pommis - 1
						Tee EditX, EditY, g
						SOUND 500, 1: SOUND 300, 1
						g = OldG
						Alue(EditX / 8, EditY / 8 - 3) = 0    'Pyyhi pois, oli mik„ tahansa
				END IF
		ELSE                'Muuten
				Tee EditX, EditY, g          'Piirr„ kuva
				Tee EditX, EditY, g          'ja pyyhi se pois
		END IF


		IF UCASE$(Kbd$) = "" THEN IF TehdaankoTasoa THEN Tallennus ELSE TeeTaso
		IF UCASE$(Kbd$) = CHR$(21) THEN IF TehdaankoTasoa THEN Lataus ELSE HaeTaso
		IF UCASE$(Kbd$) = "" THEN IF TehdaankoTasoa = 0 THEN EXIT SUB

		GOTO Loopy

END SUB

SUB HaeTaso
		CLS : LOCATE 1, 1: INPUT "Mink„ tason haet k„sittelyyn ?", TasoNumero
		OPEN "pelitas" + CHR$(TasoNumero + 64) + ".dat" FOR INPUT AS #1
				FOR a = 0 TO 41
						FOR b = 0 TO 21
								Alue(a, b) = ASC(INPUT$(1, #1))
								Tee a * 8, b * 8 + 24, Alue(a, b)
				NEXT: NEXT
				AlkuX = ASC(INPUT$(1, #1)) * 8: AlkuY = ASC(INPUT$(1, #1)) * 8
				Sisus = 1: PUT (AlkuX, AlkuY), Sisaan
				UlosX = ASC(INPUT$(1, #1)) * 8: UlosY = ASC(INPUT$(1, #1)) * 8
				pois = 1: PUT (UlosX, UlosY), Ulos
		CLOSE
		LOCATE 1, 1: PRINT "Copyrightit OK.  Valmis editointiin !"
		LOCATE 2, 1: PRINT "(P)iikit (L)„piEiP„„st„ (A)arre (S)eis"
		LOCATE 3, 1: PRINT "(K)iivet„Voi (M)uut F1: Apua (^T)uhoa"
		LOCATE 25, 1: PRINT "(^A)lku (^L)oppu (^V)almis (^U)usi";

END SUB

SUB Kirjain (x, y, Ch$)
		SELECT CASE UCASE$(Ch$):
				CASE "A":
						LineY x, y, 4: LineY x + 4, y, 4
						LineX x + 1, y + 2, 2: LineX x, y, 4
				CASE "B":
						LineY x, y + 1, 2: LineX x, y, 4
						LineX x + 1, y + 2, 3: LineX x, y + 4, 4
						LineY x + 4, y, 4
				CASE "C":
						LineY x, y, 4: LineX x, y, 4
						LineX x, y + 4, 4: LineY x + 4, y + 3, 1
						LineY x + 4, y, 1
				CASE "D":
						LineY x, y + 1, 2: LineX x, y, 4
						LineX x, y + 4, 4: LineY x + 4, y, 4
				CASE "E":
						LineY x, y + 1, 2: LineX x, y, 4
						LineX x, y + 4, 4: LineX x + 1, y + 2, 2
				CASE "F":
						LineY x, y + 1, 3: LineX x, y, 4
						LineX x + 1, y + 2, 2
				CASE "G":
						LineY x, y, 4: LineX x, y, 4
						LineX x, y + 4, 4: LineY x + 4, y + 3, 1
						LineX x + 2, y + 2, 2
				CASE "H":
						LineY x, y, 4: LineY x + 4, y, 4
						LineX x + 1, y + 2, 2
				CASE "I":
						LineY x + 2, y, 4
				CASE "J":
						LineY x + 4, y, 4: LineX x, y + 4, 4
						LineY x, y + 3, 1
				CASE "K":
						LineY x, y, 4: LineX x + 1, y + 2, 1
						LineY x + 3, y, 1: LineY x + 3, y + 3, 1
				CASE "L":
						LineY x, y, 3: LineX x, y + 4, 4
				CASE "M":
						LineY x, y, 4: LineY x + 4, y, 4
						LineX x + 1, y + 1, 2: LineY x + 2, y + 1, 1
				CASE "N":
						LineY x, y, 4: LineY x + 4, y, 4
						LineX x + 1, y + 1, 1: LineX x + 2, y + 3, 1
						LineY x + 2, y + 1, 2
				CASE "O":
						LineX x, y, 4: LineX x, y + 4, 4
						LineY x, y, 4: LineY x + 4, y, 4
				CASE "P":
						LineX x, y, 4: LineX x + 1, y + 2, 3
						LineY x, y + 1, 3: LineY x + 4, y, 2
				CASE "Q":
						LineX x, y, 4: LineY x, y, 4
						LineY x + 4, y, 4: LineX x + 3, y + 3, 1
						LineX x, y + 4, 2
				CASE "R":
						LineY x, y, 4: LineX x + 1, y, 3
						LineY x + 4, y, 2: LineX x + 1, y + 2, 3
						LineX x + 3, y + 4, 1: LineY x + 3, y + 3, 1
				CASE "S":
						LineX x, y, 4: LineX x, y + 2, 4
						LineX x, y + 4, 4
						LineY x, y, 2: LineY x + 4, y + 2, 2
				CASE "T":
						LineX x, y, 4: LineY x + 2, y + 1, 3
				CASE "U":
						LineY x, y, 4: LineY x + 3, y, 4
						LineX x, y + 4, 3
				CASE "V":
						LineY x, y, 3: LineY x + 4, y, 3
						LineX x, y + 3, 4: LineY x + 2, y + 3, 1
				CASE "W":
						LineY x, y, 4: LineY x + 2, y, 4
						LineY x + 4, y, 4: LineX x, y + 4, 4
				CASE "X":
						LineX x, y, 4: LineX x + 1, y, 2
						LineX x, y + 4, 4: LineX x + 1, y + 4, 2
						LineY x + 1, y + 1, 2: LineY x + 3, y + 1, 2
						LineX x + 1, y + 2, 2
				CASE "Y":
						LineY x, y, 2: LineY x + 4, y, 2
						LineX x, y + 2, 4: LineY x + 2, y + 2, 2
				CASE "Z":
						LineX x, y, 4: LineX x, y + 4, 4
						LineY x + 1, y + 2, 1: LineY x + 3, y + 1, 1
						LineX x + 1, y + 2, 2
				CASE "„", "Ž":
						LineY x, y, 4: LineY x + 4, y, 4
						LineX x, y + 1, 4: LineX x + 1, y + 3, 2
				CASE "”", "™":
						LineY x, y, 4: LineX x, y + 1, 4
						LineY x + 4, y, 4: LineX x, y + 4, 4

				CASE "*":
						LineY x + 1, y + 1, 2: LineY x + 3, y + 1, 2
						LineX x + 1, y + 2, 2

		END SELECT

END SUB

SUB Lataus

		GET (0, 0)-(319, 199), TsEdit: CLS
		LOCATE 1, 1: PRINT "Haluatko ladata uuden teoksen ?"
		LOCATE 2, 1: PRINT ">"; SPACE$(39);
		DO
				SOUND 500, 1: SOUND 200, 2: Talle$ = INPUT$(1)
				Talle$ = UCASE$(Talle$): LOCATE 2, 2: PRINT Talle$
		LOOP UNTIL Talle$ = "K" OR Talle$ = "Y" OR Talle$ = "E" OR Talle$ = "N" OR Talle$ = "J"
		IF Talle$ <> "E" AND Talle$ <> "N" THEN
				LOCATE 2, 2: PRINT "Tietenkin!"
				LOCATE 3, 1: PRINT "Jahas. Ja mink„h„n nimisen ?": PRINT STRING$(40, "Í");
				FOR Loataa = 1 TO Saveja
						PRINT " ";
						OPEN "PELISAV" + CHR$(64 + Loataa) + ".DAT" FOR INPUT AS #1
						Mark$ = INPUT$(1, #1)
						WHILE Mark$ <> ""
								PRINT Mark$; : Juttu$(Loataa) = Juttu$(Loataa) + Mark$
								Mark$ = INPUT$(1, #1)
						WEND: PRINT
						CLOSE
				NEXT: PRINT STRING$(40, "Í"); : Vali = 1
				Ink$ = INKEY$
				LOCATE Vali + 4, 1: PRINT "": LOCATE Vali + 4, 40: PRINT "";
				WHILE Ink$ <> CHR$(13)
						SELECT CASE Ink$
								CASE CHR$(0) + "H":
										IF Vali > 1 THEN
												LOCATE Vali + 4, 1: PRINT " ": : : LOCATE Vali + 4, 40: PRINT " ";
												Vali = Vali - 1:
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";
										ELSE
												LOCATE Vali + 4, 1: PRINT " ": : : LOCATE Vali + 4, 40: PRINT " ";
												Vali = Saveja
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";

										END IF
								CASE CHR$(0) + "P":
										IF Vali < Saveja THEN
												LOCATE Vali + 4, 1: PRINT " ": : LOCATE Vali + 4, 40: PRINT " ";
												Vali = Vali + 1
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";
										ELSE
												LOCATE Vali + 4, 1: PRINT " ": : LOCATE Vali + 4, 40: PRINT " ";
												Vali = 1:
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";
										END IF
						END SELECT: Ink$ = INKEY$
				WEND
				LOCATE 2, 1: PRINT "T„m„n siis . Sopii !         "
		ELSE
				CLS : PUT (0, 0), TsEdit: EXIT SUB
		END IF

		LOCATE 1, 1: PRINT "Selv„ . Odota v„h„n aikaa," + SPACE$(15),
		LOCATE 2, 1: PRINT "lataus k„ynniss„." + SPACE$(22);
		LINE (0, 16)-(320, 200), 0, BF
		OPEN "PELISAV" + CHR$(64 + Vali) + ".DAT" FOR INPUT AS #1
		WHILE INPUT$(1, #1) <> "": WEND
		FOR a = 0 TO 41
				FOR b = 0 TO 21
						Alue(a, b) = ASC(INPUT$(1, #1))
						Tee a * 8, b * 8 + 24, Alue(a, b)
						IF g = 101 OR g = 106 THEN Pommis = Pommis + 1: PommiX(Pommis) = a: PommiY(Pommis) = b
						IF g = 105 THEN Teles = Teles + 1: TeleX(Teles) = a * 8: TeleY(Teles) = b * 8
						IF g = 103 THEN Vihs = Vihs + 1: VihX(Vihs) = a: VihY(Vihs) = b
						IF g = 102 THEN Kivis = Kivis + 1: KiviX(Kivis) = a: KiviY(Kivis) = b
		NEXT: NEXT
		AlkuX = ASC(INPUT$(1, #1)) * 8: AlkuY = ASC(INPUT$(1, #1)) * 8
		Sisus = 1: PUT (AlkuX, AlkuY), Sisaan
		UlosX = ASC(INPUT$(1, #1)) * 8: UlosY = ASC(INPUT$(1, #1)) * 8
		pois = 1: PUT (UlosX, UlosY), Ulos

		CLOSE
		LOCATE 1, 1: PRINT "  Kuva valmis. Valmis editointiin !"
		LOCATE 2, 1: PRINT "(P)iikit (L)„piEiP„„st„ (A)arre (S)eis"
		LOCATE 3, 1: PRINT "(K)iivet„Voi (M)uut F1: Apua F2: Nimi"
		LOCATE 25, 1: PRINT "(^A)lku (^L)oppu (^V)almis (^U)usi";

END SUB

SUB LineX (EdiX, EdiY, Maara)

		SHARED EditX, EditY, g

		EX = EdiX: EY = EdiY
		EtX = EditX: EtY = EditY

		EdiX = EdiX * 8: EdiY = EdiY * 8

		EditY = EdiY

		FOR EditX = EdiX TO EdiX + Maara * 8 STEP 8
				Tee EditX, EditY, g
		NEXT
		EdiX = EX: EdiY = EY
		EditX = EtX: EditY = EtY
END SUB

SUB LineY (EdiX, EdiY, Maara)

		SHARED EditX, EditY, g

		EX = EdiX: EY = EdiY
		EtX = EditX: EtY = EditY

		EdiX = EdiX * 8: EdiY = EdiY * 8

		EditX = EdiX

		FOR EditY = EdiY TO EdiY + Maara * 8 STEP 8
				Tee EditX, EditY, g
		NEXT

		EdiX = EX: EdiY = EY
		EditX = EtX: EditY = EtY

END SUB

SUB Nimi

		SHARED g

		VanhaG = g
		g = 104
		GET (0, 0)-(319, 199), TsEdit: CLS

		Teksti 1, 1, "T„m„n*"
		Teksti 1, 7, "*pelin"
		Teksti 1, 13, "*teki*"
		Teksti 1, 19, "*Joel*"

		Valmis = ASC(INPUT$(1))
		CLS : PUT (0, 0), TsEdit

		g = VanhaG

END SUB

FUNCTION PaaseekoLapi (aksa, yy)
		At = Alue(aksa, yy)
		IF (At < 1 OR At > 20) AND At <> 102 AND At <> 106 THEN PaaseekoLapi = 1
		'x = 0: y = 0
END FUNCTION

SUB Peli (Talle)

		Taso = 1: Henget = 5: Pisteet = 0: Energia = 16
		'STOP  'Joelin v„liaikainen ratkaisu tasoihin
PeliAlkaa:
		FOR a = 1 TO 25: VihDead(a) = 0: KiviDead(a) = 0: NEXT
		CLS : Teles = 0: Pommis = 0: Kivis = 0: Vihs = 0
		IF Talle = 0 THEN
				OPEN "pelitas" + CHR$(64 + Taso) + ".dat" FOR INPUT AS #1
				FOR a = 0 TO 41
						FOR b = 0 TO 21
								Alue(a, b) = ASC(INPUT$(1, #1))
								g = Alue(a, b): Tee a * 8, b * 8 + 24, g
								IF g = 101 OR g = 106 THEN Pommis = Pommis + 1: PommiX(Pommis) = a: PommiY(Pommis) = b
								IF g = 105 THEN Teles = Teles + 1: TeleX(Teles) = a * 8: TeleY(Teles) = b * 8
								IF g = 103 THEN Vihs = Vihs + 1: VihX(Vihs) = a: VihY(Vihs) = b
								IF g = 102 THEN Kivis = Kivis + 1: KiviX(Kivis) = a: KiviY(Kivis) = b
				NEXT: NEXT
				PLAY "mbt254o3l8edc4c4c4e4fc<a>c<f2"
				AlkuX = ASC(INPUT$(1, #1)): AlkuY = ASC(INPUT$(1, #1)): PUT (AlkuX * 8, AlkuY * 8), Sisaan: PUT (AlkuX * 8, AlkuY * 8), Ukko
				UlosX = ASC(INPUT$(1, #1)): UlosY = ASC(INPUT$(1, #1)): PUT (UlosX * 8, UlosY * 8), Ulos
				UkkoX = AlkuX: UkkoY = AlkuY
		ELSE
				Lataus
				UkkoX = AlkuX / 8: UkkoY = AlkuY / 8
		END IF
		FOR a = 1 TO Vihs
				Ylo$(a) = "H"
				Ala$(a) = "P"
				Vas$(a) = "K"
				Oik$(a) = "M"
		NEXT

		CLOSE
		GET (0, 0)-(319, 199), Ts
Luuppi:
		LOCATE 1, 1: COLOR 15: PRINT USING "Pisteet: ####00 Henget: ## tasolla ###"; Pisteet; Henget; Taso
		TI# = TIMER: WHILE TI# + .03 > TIMER: WEND
		LOCATE 2, 1: PRINT "Energia: "; : FOR g = 1 TO Energia: COLOR 32 - g: PRINT "Û"; : NEXT: PRINT "         ";
		IF PaaseekoLapi(UkkoX, UkkoY - 2) AND NOT VoikoKiiveta(UkkoX, UkkoY - 3) THEN
				PUT (UkkoX * 8, UkkoY * 8), Ukko
				UkkoY = UkkoY + 1
				PUT (UkkoX * 8, UkkoY * 8), Ukko
		END IF
		SELECT CASE INKEY$
				CASE CHR$(0) + "H":
						IF VoikoKiiveta(UkkoX, UkkoY - 3) AND VoikoKiiveta(UkkoX, UkkoY - 4) THEN
								PUT (UkkoX * 8, UkkoY * 8), Ukko
								UkkoY = UkkoY - 1
								PUT (UkkoX * 8, UkkoY * 8), Ukko
						END IF
				CASE CHR$(0) + "P":
						IF VoikoKiiveta(UkkoX, UkkoY - 2) THEN
								PUT (UkkoX * 8, UkkoY * 8), Ukko
								UkkoY = UkkoY + 1
								PUT (UkkoX * 8, UkkoY * 8), Ukko
						END IF
				CASE CHR$(0) + "K":
						IF PaaseekoLapi(UkkoX - 1, UkkoY - 3) THEN
								PUT (UkkoX * 8, UkkoY * 8), Ukko
								UkkoX = UkkoX - 1
								PUT (UkkoX * 8, UkkoY * 8), Ukko
						END IF
				CASE CHR$(0) + "M":
						IF PaaseekoLapi(UkkoX + 1, UkkoY - 3) THEN
								PUT (UkkoX * 8, UkkoY * 8), Ukko
								UkkoX = UkkoX + 1
								PUT (UkkoX * 8, UkkoY * 8), Ukko
						END IF
				CASE CHR$(0) + ";": Apua2
				CASE CHR$(0) + "<": Teles = 0: Pommis = 0: Kivis = 0: Vihs = 0: GOTO PeliAlkaa
		END SELECT
		IF Energia < 1 THEN Henget = Henget - 1: Energia = 16: GOTO PeliAlkaa
		At = Alue(UkkoX, UkkoY - 3)
		IF At = 105 THEN
				PUT (UkkoX * 8, UkkoY * 8), Ukko
				AranDee = INT(RND * Teles + 1)
				UkkoX = TeleX(AranDee) / 8
				UkkoY = TeleY(AranDee) / 8 + 3
				PUT (UkkoX * 8, UkkoY * 8), Ukko
		END IF
		FOR KiL = 1 TO Kivis
				IF KiviDead(KiL) THEN KiL = KiL + 1
				IF KiL > Kivis THEN EXIT FOR
				IF PaaseekoLapi(KiviX(KiL), KiviY(KiL) + 1) THEN
						PUT (KiviX(KiL) * 8, KiviY(KiL) * 8 + 24), Kivi
						Alue(KiviX(KiL), KiviY(KiL)) = 0
						KiviY(KiL) = KiviY(KiL) + 1
						VarmuudenVuoksi$ = INKEY$
						Alue(KiviX(KiL), KiviY(KiL)) = 102
						PUT (KiviX(KiL) * 8, KiviY(KiL) * 8 + 24), Kivi
				END IF
				IF KiviX(KiL) = UkkoX AND KiviY(KiL) = UkkoY THEN
						Energia = Energia - 8
				END IF

		NEXT
		FOR VL = 1 TO Vihs
				IF VihDead(VL) THEN VL = VL + 1
				IF VL > Vihs THEN GOTO VihollisetKuolleet
				Vt = Alue(VihX(VL), VihY(VL))
				IF Vt = 105 THEN                 'Jos vihollinen osuu teleporttiin
						PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
						AranDee = INT(RND * Teles + 1)
						VihX(VL) = TeleX(AranDee) / 8
						VihY(VL) = TeleY(AranDee) / 8
						VarmuudenVuoksi$ = INKEY$
						PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
				END IF
				IF Vt < 41 AND Vt > 30 THEN
						Tee VihX(VL) * 8, VihY(VL) * 8 + 24, Vt
						Alue(VihX(VL), VihY(VL)) = 0
				END IF
				IF Vt < 51 AND Vt > 40 THEN
						VihDead(VL) = 1
				END IF
				FOR KiL = 1 TO Kivis
						IF KiviX(KiL) = VihX(VL) AND KiviY(KiL) = VihY(VL) THEN
								VihDead(VL) = 1
						END IF
				NEXT
				PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
				IF VihX(VL) < UkkoX THEN VihX$ = Oik$(VL)
				IF VihX(VL) > UkkoX THEN VihX$ = Vas$(VL)
				IF VihY(VL) - 3 < UkkoY THEN VihY$ = Ala$(VL)
				IF VihY(VL) + 3 > UkkoY THEN VihY$ = Ylo$(VL)
				PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
				IF PaaseekoLapi(VihX(VL), VihY(VL) + 1) AND NOT VoikoKiiveta(VihX(VL), VihY(VL)) THEN
						PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
						VihY(VL) = VihY(VL) + 1
						PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
				END IF
				SELECT CASE VihY$
						CASE "H":
								IF VoikoKiiveta(VihX(VL), VihY(VL)) THEN
										IF VoikoKiiveta(VihX(VL), VihY(VL) - 1) THEN
												PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
												VihY(VL) = VihY(VL) - 1
												PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
										ELSE
												SWAP Ylo$(VL), Ala$(VL)
										END IF
								END IF
						CASE "P":
								IF VoikoKiiveta(VihX(VL), VihY(VL) + 1) THEN
										PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
										VihY(VL) = VihY(VL) + 1
										PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
								ELSE
										IF VoikoKiiveta(VihX(VL), VihY(VL)) THEN
												SWAP Ylo$(VL), Ala$(VL)
										END IF
								END IF
				END SELECT
				SELECT CASE VihX$
						CASE "K":
								IF PaaseekoLapi(VihX(VL) - 1, VihY(VL)) THEN
										PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
										VihX(VL) = VihX(VL) - 1
										PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
								ELSE
										SWAP Oik$(VL), Vas$(VL)
								END IF
						CASE "M":
								IF PaaseekoLapi(VihX(VL) + 1, VihY(VL)) THEN
										PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
										VihX(VL) = VihX(VL) + 1
										PUT (VihX(VL) * 8, VihY(VL) * 8 + 24), Vih1
								ELSE
										SWAP Oik$(VL), Vas$(VL)
								END IF
				END SELECT
				IF VihX(VL) = UkkoX AND VihY(VL) + 3 = UkkoY THEN
						Energia = Energia - 1
				END IF
		NEXT
VihollisetKuolleet:

		IF At = 104 THEN Tee UkkoX * 8, UkkoY * 8, At: Henget = Henget + 1: Alue(UkkoX, UkkoY - 3) = 0
		IF At = 107 THEN Tee UkkoX * 8, UkkoY * 8, At: Alue(UkkoX, UkkoY - 3) = 0: IF Energia < 16 THEN Energia = Energia + 2
		IF At < 51 AND At > 40 THEN
				Henget = Henget - 1
				GOTO PeliAlkaa
		END IF
		IF At < 41 AND At > 30 THEN
				Pisteet = Pisteet + At / 10
				Tee UkkoX * 8, UkkoY * 8, At
				Alue(UkkoX, UkkoY - 3) = 0
		END IF
		IF UkkoX = UlosX AND UkkoY = UlosY THEN
				Taso = Taso + 1
				GOTO PeliAlkaa
		END IF

GOTO Luuppi
END SUB

SUB PiirraKuvat

		SCREEN 2: SCREEN 0: SCREEN 13

		PALETTE 17, 5 + 5 * 256 + 65536 * 5: PALETTE 250, 20 + 14 * 256 + 24 * 65536: PALETTE 251, 20 + 17 * 256 + 27 * 65536: PALETTE 252, 20 + 20 * 256 + 30 * 65536: PALETTE 253, 20 + 23 * 256 + 33 * 65536: PALETTE 254, 20 + 30 * 256 + 40 * 65536
		LINE (1, 0)-(1, 7), 167: LINE (6, 7)-(6, 0), 167: LINE (1, 2)-(6, 2), 164: LINE (1, 5)-(6, 5), 164
		GET (0, 0)-(7, 7), Tikas

		LINE (0, 0)-(7, 7), 0, BF: LINE (1, 1)-(13, 6), 21, BF: LINE (0, 3)-(13, 3), 25: LINE (0, 0)-(2, 7), 17, B
		LINE (2, 1)-(11, 6), 17, B: LINE (3, 5)-(10, 5), 17: LINE (11, 0)-(13, 7), 17, B
		GET (0, 0)-(7, 7), Pala1
		GET (3, 0)-(10, 7), Pala2
		GET (13, 7)-(6, 0), Pala3

		LINE (0, 0)-(15, 15), 0, BF: LINE (1, 0)-(6, 13), 21, BF
		LINE (4, 1)-(4, 12), 25: LINE (0, 0)-(7, 2), 17, B: LINE (0, 11)-(7, 13), 17, B: LINE (1, 2)-(6, 11), 17, B: LINE (2, 2)-(2, 11), 17
		GET (0, 0)-(7, 7), Pala4
		GET (0, 3)-(7, 10), Pala5
		GET (0, 6)-(7, 13), Pala6

		LINE (0, 0)-(15, 15), 0, BF: CIRCLE (4, 4), 3, 70: PAINT (4, 4), 73, 70: PSET (4, 4), 1: PSET (6, 4), 1:
		GET (0, 0)-(7, 7), Ukko

		LINE (0, 0)-(7, 7), 0, BF: PALETTE 180, 256 * 10 + 15 + 65536 * 15: PALETTE 181, 256 * 30 + 30 + 65536 * 30: PALETTE 182, 256 * 50 + 45 + 65536 * 45: LINE (0, 3)-(7, 3), 180: LINE (0, 0)-(7, 0), 182: LINE (0, 1)-(7, 2), 181, BF
		LINE (0, 4)-(7, 4), 182: LINE (0, 5)-(7, 6), 181, BF: LINE (0, 7)-(7, 7), 180: LINE (4, 0)-(4, 2), 182: LINE (6, 4)-(6, 6), 182: LINE (3, 0)-(3, 3), 180: LINE (5, 4)-(5, 7), 180
		GET (0, 0)-(7, 7), Tiili

		LINE (0, 0)-(15, 15), 0, BF: CIRCLE (4, 4), 3, &H27: PAINT (4, 4), 4, &H27: PSET (4, 4), 1
		PSET (6, 4), 1
		GET (0, 0)-(7, 7), Vih1

		COLOR &H27: PRINT CHR$(3): LINE (2, 0)-(1, 1), 15: LINE (3, 6)-(6, 3), 4: LINE (2, 6)-(6, 2), 4
		GET (0, 0)-(7, 7), Loppu

		COLOR 15: LINE (0, 0)-(7, 7), 0, BF: LINE (1, 6)-(1, 4), 250: LINE (2, 7)-(5, 3), 253, BF: LINE (6, 6)-(6, 4), 253: LINE (4, 1)-(5, 1), 254
		LINE (5, 2)-(6, 2), 253: LINE (2, 4)-(2, 3), 250: PSET (2, 7), 250: PSET (2, 4), 250: PSET (3, 3), 250: LINE (5, 7)-(6, 4), 254
		GET (0, 0)-(7, 7), Raha1

		LINE (0, 0)-(15, 15), 0, BF: LINE (3, 7)-(0, 3), 7: LINE (0, 3)-(2, 1), 7: LINE (2, 1)-(5, 1), 7: LINE (5, 1)-(7, 3), 7: LINE (7, 3)-(3, 7), 7: PAINT (4, 4), 15, 7: LINE (3, 7)-(2, 3), 9: LINE (3, 7)-(5, 3), 9: LINE (1, 3)-(2, 2), 9
		LINE (5, 3)-(4, 2), 9
		GET (0, 0)-(7, 7), Raha2

		LINE (0, 0)-(15, 15), 0, BF: LINE (1, 5)-(1, 10), 17: LINE (2, 3)-(13, 12), 17, BF: LINE (5, 1)-(10, 1), 17: LINE (3, 13)-(12, 13), 17: LINE (5, 14)-(10, 14), 17: LINE (3, 2)-(12, 2), 17
		LINE (14, 5)-(14, 10), 17: LINE (7, 7)-(8, 8), 0, B: LINE (5, 2)-(10, 2), 21: LINE (4, 12)-(11, 12), 21: LINE (11, 12)-(13, 10), 21: LINE (13, 10)-(13, 5), 21: LINE (13, 5)-(10, 2), 21: LINE (10, 2)-(5, 2), 21: LINE (5, 2)-(3, 4), 21
		LINE (3, 4)-(3, 11), 21: PSET (4, 3), 20: PSET (12, 3), 21: LINE (5, 3)-(10, 11), 25, B: LINE (12, 11)-(4, 4), 25, B: LINE (11, 5)-(11, 10), 25: LINE (5, 6)-(5, 9), 21: LINE (11, 8)-(11, 6), 21: LINE (11, 6)-(9, 4), 21: LINE (9, 4)-(7, 4),  _
21
		LINE (10, 8)-(10, 6), 17
		GET (0, 0)-(7, 7), Pala0
		GET (8, 0)-(15, 7), Pala7
		GET (0, 8)-(7, 15), Pala8
		GET (8, 8)-(15, 15), Pala9

		LINE (0, 0)-(15, 15), 0, BF: LINE (1, 7)-(3, 1), 25: LINE (2, 7)-(3, 1), 23: LINE (3, 7)-(3, 1), 22: LINE (4, 7)-(3, 1), 20: LINE (5, 7)-(3, 1), 19: LINE (6, 7)-(3, 1), 18: LINE (7, 7)-(3, 1), 16: LINE (0, 7)-(3, 2), 27
		GET (0, 0)-(7, 7), Nasta1

		LINE (0, 0)-(15, 15), 0, BF: LINE (1, 0)-(3, 6), 25: LINE (2, 0)-(3, 6), 23: LINE (3, 0)-(3, 6), 22: LINE (4, 0)-(3, 6), 20: LINE (5, 0)-(3, 6), 19: LINE (6, 0)-(3, 6), 18: LINE (7, 0)-(3, 6), 16: LINE (0, 0)-(3, 5), 27
		GET (0, 0)-(7, 7), Nasta2

		LINE (0, 0)-(7, 7), 0, BF: LINE (0, 0)-(7, 4), 25: LINE (0, 1)-(7, 4), 23: LINE (0, 2)-(7, 4), 22: LINE (0, 3)-(7, 4), 20: LINE (0, 4)-(7, 4), 19: LINE (0, 5)-(7, 4), 18: LINE (0, 6)-(7, 4), 17: LINE (0, 7)-(7, 4), 16
		GET (0, 0)-(7, 7), Nasta3

		LINE (0, 0)-(7, 7), 0, BF: LINE (7, 0)-(0, 4), 25: LINE (7, 1)-(0, 4), 23: LINE (7, 2)-(0, 4), 22: LINE (7, 3)-(0, 4), 20: LINE (7, 4)-(0, 4), 19: LINE (7, 5)-(0, 4), 18: LINE (7, 6)-(0, 4), 17: LINE (7, 7)-(0, 4), 16
		GET (0, 0)-(7, 7), Nasta4

		LINE (0, 0)-(7, 7), 0, BF: LINE (4, 0)-(4, 1), 2: LINE (3, 2)-(3, 3), 2: LINE (4, 4)-(4, 5), 2: LINE (3, 6)-(3, 7), 2: PSET (2, 1), 10: PSET (5, 3), 10: PSET (2, 5), 10: PSET (5, 7), 10
		GET (0, 0)-(7, 7), Liaani

		LINE (0, 0)-(7, 7), 0, BF: PALETTE 202, 20 + 10 * 256 + 65536 * 5: PALETTE 201, 40 + 30 * 256 + 65536 * 20: PALETTE 200, 30 + 20 * 256 + 65536 * 10: CIRCLE (103, 104), 4, 202: CIRCLE (103, 104), 3, 200: PAINT (103, 104), 201, 200
		GET (100, 100)-(107, 107), Kivi

		PALETTE 170, 65536 * 40: PALETTE 171, 65536 * 50 + 256 * 20
		PALETTE 172, 65536 * 60 + 256 * 40: PALETTE 173, 50 + 65536 * 63 + 256 * 63
		LINE (0, 0)-(7, 7), 0, BF: LINE (0, 0)-(7, 0), 170: LINE (0, 7)-(7, 7), 170
		LINE (1, 1)-(6, 6), 171, B: LINE (2, 2)-(5, 5), 172, BF
		LINE (2, 2)-(2, 5), 173: LINE (2, 3)-(4, 4), 173, B: LINE (4, 2)-(4, 5), 173
		GET (0, 0)-(7, 7), Lissu

		LINE (0, 0)-(7, 7), 0, BF: LINE (0, 0)-(7, 0), 170: LINE (0, 7)-(7, 7), 170
		LINE (1, 1)-(6, 6), 171, B: LINE (2, 2)-(5, 5), 172, BF
		LINE (2, 2)-(2, 6), 173: LINE (2, 2)-(4, 2), 173
		LINE (2, 5)-(4, 6), 173: LINE (2, 4)-(4, 4), 173
		GET (0, 0)-(7, 7), Enkku

		LINE (0, 0)-(7, 7), 0, BF: PALETTE 50, 20: PALETTE 51, 25: PALETTE 52, 35: PALETTE 53, 50: PALETTE 14, 35 + 256 * 30: LINE (2, 2)-(1, 3), 52: LINE (1, 3)-(4, 6), 51: LINE (2, 2)-(4, 4), 52: LINE (4, 6)-(5, 5), 52: LINE (2, 3)-(5, 6), 53
		LINE (1, 2)-(0, 1), 14
		GET (0, 0)-(7, 7), Pommi

		LINE (16, 8)-(23, 8), 19: LINE (16, 9)-(23, 9), 18: LINE (16, 10)-(23, 13), 17, B: LINE (16, 11)-(23, 12), 17, B
		LINE (16, 14)-(23, 14), 18: LINE (16, 15)-(23, 15), 19: LINE (17, 10)-(17, 13), 15: LINE (19, 10)-(19, 13), 15
		LINE (22, 10)-(22, 13), 15: LINE (19, 10)-(22, 13), 15
		GET (16, 8)-(25, 15), Sisaan

		LINE (24, 8)-(31, 8), 19: LINE (24, 9)-(31, 9), 18: LINE (24, 10)-(31, 13), 17, B: LINE (24, 11)-(31, 12), 17, B
		LINE (24, 14)-(31, 14), 18: LINE (24, 15)-(31, 15), 19: DRAW "bm24,8": DRAW "c15rd2lu2"
		DRAW "bm26,10": DRAW "d2r2u2": DRAW "bm29,13": DRAW "r2ld2"
		GET (24, 8)-(31, 15), Ulos

		DRAW "bm10,40": DRAW "c56r3f2d3g2l2h2u2er2fdgh": DRAW "bm9,42": DRAW "c1er3drd3ldl2ulu2r2d"
		GET (8, 40)-(15, 47), Tele

		PSET (27, 28), 40
		GET (24, 24)-(31, 31), Pum0

		DRAW "bm19,27": DRAW "c15rdlu2c44rfdglhueuc42rf2dg2lh2ue2uc40rf3dg3lh3ue3"
		GET (16, 24)-(23, 31), Pum3

		DRAW "bm11,27": DRAW "c42rdlu2c40rfdglhue"
		GET (8, 24)-(15, 31), Pum1

		DRAW "bm3,27": DRAW "c44rdlu2c42rfdglhueuc40rf2dg2lh2ue2"
		GET (0, 24)-(7, 31), Pum2

		DRAW "bm28,28": DRAW "c25rdlu2c22rfdglhueuc19r2drd3ldl3ulu3ru2c15h"
		GET (24, 24)-(31, 31), Pommi2


		CLS

END SUB

SUB Tallennus

		SHARED Saveja

		OriginalSaves = Saveja
		GET (0, 0)-(319, 199), TsEdit: CLS


		LOCATE 1, 1: PRINT "Haluatko tallentaa teoksesi ensin ?"
		LOCATE 2, 1: PRINT ">"; SPACE$(39);
		DO
				SOUND 500, 1: SOUND 200, 2: Talle$ = INPUT$(1)
				Talle$ = UCASE$(Talle$): LOCATE 2, 2: PRINT Talle$
		LOOP UNTIL Talle$ = "K" OR Talle$ = "Y" OR Talle$ = "E" OR Talle$ = "N" OR Talle$ = "J"
		IF Talle$ <> "E" AND Talle$ <> "N" THEN
				LOCATE 1, 1
				IF Sisus = 0 THEN PRINT "Virhe! Alkua ei ole tehty !            ": Virhe = 1
				IF pois = 0 THEN PRINT "Virhe! Loppua ei ole tehty !           ": Virhe = 1
				IF Teles = 1 THEN PRINT "Virhe! Teleportteja pit„„ olla enemm„n !": Virhe = 1
				IF Teles > 6 THEN PRINT "Virhe! Teleportteja saa olla enint. 6!": Virhe = 1
				IF Vihs > 10 THEN PRINT "Virhe! Vihollisia saa olla enint„„n 10!": Virhe = 1
				IF Pommis > 10 THEN PRINT "Virhe! Pommeja saa olla enint„„n 10!": Virhe = 1
				IF Kivis > 10 THEN PRINT "Virhe! Kivi„ saa olla enint„„n 10!": Virhe = 1
				IF Virhe = 1 THEN
						LOCATE 20, 1: PRINT "Virheit„ l”ydetty, siis talletuksesta"
						LOCATE 21, 1: PRINT "ei tule mit„„n.  Korjaa virheesi.    "
						Nappi$ = INPUT$(1): Virhe = 0: CLS : PUT (0, 0), TsEdit: EXIT SUB
				END IF

				LOCATE 2, 2: PRINT "Tietenkin!"
				LOCATE 3, 1: PRINT "Jahas. Ja mihink„h„n n„ist„ ?": PRINT STRING$(40, "Í");
				FOR Loataa = 1 TO Saveja
						PRINT " ";
						OPEN "PELISAV" + CHR$(64 + Loataa) + ".DAT" FOR INPUT AS #1
						Mark$ = INPUT$(1, #1)
						WHILE Mark$ <> ""
								PRINT Mark$; : Juttu$(Loataa) = Juttu$(Loataa) + Mark$
								Mark$ = INPUT$(1, #1)
						WEND: PRINT
						CLOSE
				NEXT: PRINT : PRINT STRING$(40, "Í"); : Vali = 1
				Ink$ = INKEY$
				LOCATE Vali + 4, 1: PRINT ""
				WHILE Ink$ <> CHR$(13)
						SELECT CASE Ink$
								CASE CHR$(0) + "H":
										IF Vali > 1 THEN
												LOCATE Vali + 4, 1: PRINT " "; : LOCATE Vali + 4, 40: PRINT " ";
												Vali = Vali - 1:
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";
										ELSE
												LOCATE Vali + 4, 1: PRINT " "; : LOCATE Vali + 4, 40: PRINT " ";
												Vali = Saveja + 1:
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";

										END IF
								CASE CHR$(0) + "P":
										IF Vali < Saveja + 1 THEN
												LOCATE Vali + 4, 1: PRINT " "; : LOCATE Vali + 4, 40: PRINT " ";
												Vali = Vali + 1:
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";
										ELSE
												LOCATE Vali + 4, 1: PRINT " "; : LOCATE Vali + 4, 40: PRINT " ";
												Vali = 1:
												LOCATE Vali + 4, 1: PRINT ""; : LOCATE Vali + 4, 40: PRINT "";
										END IF
						END SELECT: Ink$ = INKEY$
				WEND
				IF Vali = Saveja + 1 THEN
						LOCATE 2, 1: PRINT "Siis uusi talletus.  Kirjoita         "
						LOCATE 3, 1: PRINT "Talletuksesi kutsumanimi.             "
						LOCATE Saveja + 5, 1: PRINT "";
						Name$ = INKEY$
						WHILE Nappi$ <> CHR$(13)
								IF LEN(Name$) < 38 AND LEFT$(Nappi$, 1) <> CHR$(0) THEN Name$ = Name$ + Nappi$ ELSE SOUND 500, 1: SOUND 200, 2
								IF Nappi$ = "" THEN Name$ = LEFT$(Name$, LEN(Name$) - 1)
								IF Nappi$ = "" THEN CLS : PUT (0, 0), TsEdit: EXIT SUB
								LOCATE Saveja + 5, 2: PRINT Name$; "_";
								Nappi$ = INKEY$
								IF Nappi$ = "" THEN Name$ = LEFT$(Name$, LEN(Name$) - 1)
						WEND
						Saveja = Saveja + 1
						SHELL "attrib saves.dat -r>nul"
						OPEN "SAVES.DAT" FOR OUTPUT AS #1
						PRINT #1, CHR$(Saveja);
						CLOSE
						SHELL "attrib saves.dat +r>nul"
				ELSE
						LOCATE 1, 1: PRINT "Mutta siin„h„n on jo!  Haluatko silti"
						LOCATE 2, 1: PRINT "tallettaa t„h„n paikkaan ?           "
						LOCATE 3, 1: PRINT ">" + SPACE$(39);
						DO
								SOUND 500, 1: SOUND 200, 2: Talle$ = INPUT$(1)
								Talle$ = UCASE$(Talle$): LOCATE 3, 2: PRINT Talle$
						LOOP UNTIL Talle$ = "K" OR Talle$ = "Y" OR Talle$ = "E" OR Talle$ = "N" OR Talle$ = "J"
						IF Talle$ <> "E" AND Talle$ <> "N" THEN
								LOCATE 1, 1: PRINT "Siis edellisen p„„lle.  Kirjoita teok-"
								LOCATE 2, 1: PRINT "sesi kutsumanimi tai paina pelk„st„„n "
								LOCATE 3, 1: PRINT "ENTER,jos haluat k„ytt„„ vanhaa nime„."
								LOCATE Vali + 4, 1: PRINT "";
								Name$ = INKEY$
								WHILE Nappi$ <> CHR$(13)
										IF LEN(Name$) < 38 AND LEFT$(Nappi$, 1) <> CHR$(0) THEN Name$ = Name$ + Nappi$ ELSE SOUND 500, 1: SOUND 200, 2
										IF Nappi$ = "" THEN Name$ = LEFT$(Name$, LEN(Name$) - 1)
										LOCATE Vali + 4, 2: PRINT Name$; "_";
										IF Nappi$ = "" THEN CLS : PUT (0, 0), TsEdit: EXIT SUB
										Nappi$ = INKEY$
										IF Nappi$ = "" THEN Name$ = LEFT$(Name$, LEN(Name$) - 1)
								WEND
								IF Name$ = "" THEN Name$ = Juttu$(Vali)
						ELSE
								CLS : PUT (0, 0), TsEdit: EXIT SUB
						END IF
				END IF
		ELSE
				CLS : PUT (0, 0), TsEdit: EXIT SUB
		END IF
		LOCATE 3, 1: PRINT "Tallennus k„ynniss„ .  .  ." + SPACE$(13);
		IF OriginalSaves = Saveja THEN g$ = "attrib pelisav" + CHR$(64 + Vali) + ".dat -r > nul": SHELL g$
		OPEN "PELISAV" + CHR$(64 + Vali) + ".DAT" FOR OUTPUT AS #1
		PRINT #1, Name$; "";
		FOR a = 0 TO 41
				FOR b = 0 TO 21
						PRINT #1, CHR$(Alue(a, b));
		NEXT: NEXT
		PRINT #1, CHR$(AlkuX / 8); CHR$(AlkuY / 8);
		PRINT #1, CHR$(UlosX / 8); CHR$(UlosY / 8);
		CLOSE
		g$ = "attrib pelisav" + CHR$(64 + Vali) + ".dat +r >nul"
		SHELL g$

		CLS :   PUT (0, 0), TsEdit
END SUB

SUB Tee (EditX, EditY, g)
		SELECT CASE g
				CASE 1: PUT (EditX, EditY), Pala0 '1-20 : Kuin tiili (Mm. Putket)
				CASE 2: PUT (EditX, EditY), Pala1
				CASE 3: PUT (EditX, EditY), Pala2
				CASE 4: PUT (EditX, EditY), Pala3
				CASE 5: PUT (EditX, EditY), Pala4
				CASE 6: PUT (EditX, EditY), Pala5
				CASE 7: PUT (EditX, EditY), Pala6
				CASE 8: PUT (EditX, EditY), Pala7
				CASE 9: PUT (EditX, EditY), Pala8
				CASE 10: PUT (EditX, EditY), Pala9
				CASE 11 TO 20: PUT (EditX, EditY), Tiili

				CASE 21: PUT (EditX, EditY), Tikas  '21-30 : Kiivett„v„t
				CASE 26: g = 22
				CASE 27 TO 30: PUT (EditX, EditY), Liaani

				CASE 31: PUT (EditX, EditY), Raha1 '31-40 : Arvokkaat
				CASE 32 TO 40: PUT (EditX, EditY), Raha2

				CASE 41: PUT (EditX, EditY), Nasta1 '41-50 : Piikkikk„„t
				CASE 42: PUT (EditX, EditY), Nasta2
				CASE 43: PUT (EditX, EditY), Nasta3
				CASE 44 TO 50: PUT (EditX, EditY), Nasta4

				CASE 101: PUT (EditX, EditY), Pommi '101- : Erikoiset (Mm. Pommi)
				CASE 102: PUT (EditX, EditY), Kivi
				CASE 103: PUT (EditX, EditY), Vih1
				CASE 104: PUT (EditX, EditY), Lissu
				CASE 105: PUT (EditX, EditY), Tele
				CASE 106: PUT (EditX, EditY), Pommi2
				CASE 107 TO 120: PUT (EditX, EditY), Enkku
		END SELECT

END SUB

SUB TeeTaso
		GET (0, 0)-(319, 199), TsEdit: CLS
		IF Sisus = 0 THEN PRINT "Virhe! Alkua ei ole tehty !            ": Virhe = 1
		IF pois = 0 THEN PRINT "Virhe! Loppua ei ole tehty !           ": Virhe = 1
		IF Teles = 1 THEN PRINT "Virhe! Teleportteja pit„„ olla enemm„n !": Virhe = 1
		IF Teles > 6 THEN PRINT "Virhe! Teleportteja saa olla enint. 6!": Virhe = 1
		IF Vihs > 10 THEN PRINT "Virhe! Vihollisia saa olla enint„„n 10!": Virhe = 1
		IF Pommis > 10 THEN PRINT "Virhe! Pommeja saa olla enint„„n 10!": Virhe = 1
		IF Kivis > 10 THEN PRINT "Virhe! Kivi„ saa olla enint„„n 10!": Virhe = 1
		IF Virhe = 1 THEN
				LOCATE 20, 1: PRINT "Virheit„ l”ydetty, siis talletuksesta"
				LOCATE 21, 1: PRINT "ei tule mit„„n.  Korjaa virheesi.    "
				Nappi$ = INPUT$(1): Virhe = 0: CLS : PUT (0, 0), TsEdit: EXIT SUB
		END IF
		LOCATE 1, 1: INPUT "Mink„ tason teit juuri ?", TasoNumero
		OPEN "pelitas" + CHR$(TasoNumero + 64) + ".dat" FOR OUTPUT AS #1
				FOR a = 0 TO 41
						FOR b = 0 TO 21
								PRINT #1, CHR$(Alue(a, b));
				NEXT: NEXT
				PRINT #1, CHR$(AlkuX / 8); CHR$(AlkuY / 8);
				PRINT #1, CHR$(UlosX / 8); CHR$(UlosY / 8);
		CLOSE
		CLS : PUT (0, 0), TsEdit
END SUB

SUB Teksti (x, y, Text$)
		FOR Text = 1 TO LEN(Text$)
				Kirjain x + Text * 6 - 6, y, MID$(Text$, Text, 1)
		NEXT
END SUB

FUNCTION VoikoKiiveta (aksa, yy)
		At = Alue(aksa, yy)
		IF (At < 31 AND At > 20) THEN VoikoKiiveta = 1
		'x = 0: y = 0
END FUNCTION

