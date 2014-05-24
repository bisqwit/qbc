tokcase(ABS,          "(N)");
tokcase(ATN,          "(N)");
tokcase(CDBL,         "(N)");
tokcase(CINT,         "(N)");
tokcase(CLNG,         "(N)");
tokcase(COS,          "(N)");
tokcase(SIN,          "(N)");
tokcase(CSNG,         "(N)");
tokcase(EXP,          "(N)");
tokcase(FIX,          "(N)");
tokcase(INP,          "(N)");
tokcase(INT,          "(N)");
tokcase(LOG,          "(N)");
tokcase(LPOS,         "(N)");
tokcase(PEEK,         "(N)");
tokcase(SQR,          "(N)");
tokcase(SGN,          "(N)");
tokcase(TAN,          "(N)");
tokcase(LOC,          "(N)");
tokcase(LOF,          "(N)");
     // string -> numeric functions
tokcase(ASC,          "(S)");
tokcase(CVD,          "(S)");
tokcase(CVI,          "(S)");
tokcase(CVL,          "(S)");
tokcase(CVS,          "(S)");
tokcase(VAL,          "(S)");
     // implied -> numeric functions
tokcase(CSRLIN,       "");
tokcase(ERL,          "");
tokcase(ERR,          "");
tokcase(FREEFILE,     "");
tokcase(TIMER,        "");
     // any -> numeric functions
tokcase(LEN,          "(X)");
tokcase(FRE,          "(X)");
     // var_ref -> numeric
tokcase(VARPTR,       "(V)");
tokcase(VARSEG,       "(V)");
     // other
tokcase(FILEATTR,     "(N,N)");
tokcase(POINT,        "(N?,n)");
tokcase(RND,          "(N)"
                      "|");
tokcase(PLAY,         "(N)"); // TODO: param can be ignored
tokcase(POS,          "(X)"); // TODO: param can be ignored

tokcase(SCREEN,       "(N,N,N)"
                      "|"
                      "(N,N)");
tokcase(PMAP,         "(N,N)");
tokcase(qb64NEWIMAGE, "(N,N?,n)");

tokcase(INSTR,        "(N,S,S)"
                      "|"
                      "(S,S)");
tokcase(qb64KEYDOWN,  "(N)");

    /* Sound functions */
tokcase(qb64SNDRAWLEN, "");
tokcase(qb64SNDRATE,   "");
tokcase(qb64SNDOPEN,   "(S?,s)");
tokcase(qb64SNDPAUSED, "(N)");
tokcase(qb64SNDPLAYING, "(N)");
tokcase(qb64SNDCOPY,   "(N)");
