f$ = "+#.##^^^^"  : GOSUB test
f$ = "+##.##^^^^" : GOSUB test
f$ = "###.##^^^^^" : GOSUB test
f$ = "###.##^^^^^+" : GOSUB test
f$ = "$$#.##^^^^" : GOSUB test
f$ = "**#.##^^^^" : GOSUB test
f$ = "**$.##^^^^" : GOSUB test
f$ = "#.##^^^^" : GOSUB test

f$ = "##,#####": GOSUB test
f$ = "#,#####": GOSUB test
f$ = "##,#####.##########": GOSUB test

print using "a&b&c";"X"

END

test:
	f$ = "[" + f$ + "]"
	v# =  123456.123 : PRINT USING f$;v#
	v# = -123456.123 : PRINT USING f$;v#
	RETURN
