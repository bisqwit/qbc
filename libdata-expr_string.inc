     // numeric -> string functions
tokcase(CHR_S,        "(N)")
/*
				"const std::string B_FuncCHR_S(long n) __attribute__((regparm(2)))",
				"const std::string B_FuncCHR_S(long n)\n"
				"{\n"
				"    if(unlikely(n < 0 || n > 255)) B_ERROR(5); // illegal function call"
				"    return std::string( std::size_t(1), char(n) );\n"
				"}\n")
*/
tokcase(HEX_S,        "(N)");
tokcase(MKD_S,        "(N)");
tokcase(MKI_S,        "(N)");
tokcase(MKL_S,        "(N)");
tokcase(MKS_S,        "(N)");
tokcase(OCT_S,        "(N)");
tokcase(qbcBIN_S,     "(N)");
tokcase(SPACE_S,      "(N)");
tokcase(STR_S,        "(N)");
     // string -> string functions
tokcase(LCASE_S,      "(S)");
tokcase(LTRIM_S,      "(S)");
tokcase(RTRIM_S,      "(S)");
tokcase(UCASE_S,      "(S)");
     // implied -> string functions
tokcase(DATE_S,       "");
tokcase(INKEY_S,      "");
tokcase(TIME_S,       "");
tokcase(COMMAND_S,    "");
     // any -> string functions
tokcase(ENVIRON_S,    "(S)"
                      "|"
                      "(N)");
     // var_ref -> string
tokcase(VARPTR_S,     "(V)");
     // other
tokcase(LEFT_S,       "(S,N)");
tokcase(RIGHT_S,      "(S,N)");
tokcase(STRING_S,     "(N,S)"
                      "|"
                      "(N,N)");
tokcase(INPUT_S,      "(N?,f)");
tokcase(MID_S,        "(S,N?,N)");
