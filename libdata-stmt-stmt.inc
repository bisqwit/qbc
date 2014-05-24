tokcase(MID_S,    "(V,N?,N)=S");
tokcase(ASC,      "(V,N)=N"); // qb64 extension. Does MID$(s,index,1)=CHR$(value)
tokcase(SWAP,     "V,V");
     /* system commands */
tokcase(STOP,      "");
tokcase(END,       "");
tokcase(SYSTEM,   "");
tokcase(SHELL,    "s");
tokcase(SLEEP,    "n");
tokcase(POKE,     "N,N");
tokcase(OUT,      "N,N");
tokcase(WAIT,     "N,N,n");
tokcase(DEFSEG,   "?=N");
tokcase(TIME_S,   "=S");
tokcase(DATE_S,   "=S");
tokcase(CLEAR,    "n?,n?,n");
tokcase(BEEP,     "");
tokcase(NOISE,    "n,n,n");
tokcase(SOUND,    "n,n");

tokcase(KILL,     "S");
tokcase(FILES,    "s");
tokcase(SEEK,     "F,N");
tokcase(CHDIR,    "S");
tokcase(MKDIR,    "S");
tokcase(RMDIR,    "S");
tokcase(ERROR,    "N");

     /* graphics commands */
tokcase(LOCATE,   "n?,n?,n?,n?,n");  // row,col, cursor_{vis,start,stop}
tokcase(SCREEN,   "n?,n?,n?,n");     // mode,colorswitch,apage,vpage
tokcase(COLOR,    "n?,n?,n");        // fg,bg,border
tokcase(PAINT,    "P,S?,n?,s"
                  "|"
                  "P?,n?,n"); // coord, pattern/paint, bordercolor, background
tokcase(CIRCLE,   "P,N?,n?,n?,n?,n"); // coord, radius, color, start, end, aspect
tokcase(PSET,     "P?,n"); //coord,color
tokcase(PRESET,   "P?,n");
tokcase(CLS,      "n");   //clear_level (0/1/2)
tokcase(DRAW,     "S");
tokcase(GET,      "P-P,A"
                  "|"
                  "F?,n?,V"); // File I/O
tokcase(PUT,      "P,A?,zp"
                  "|"
                  "F?%n?,V");
tokcase(VIEW_PRINT,    "N ZT N"
                       "|");
tokcase(VIEW,           "zs C-C?,n?,n"); // [SCREEN] coord-coord,color,border
tokcase(PALETTE_USING,  "A");
tokcase(PALETTE,        "n?,n");
tokcase(LINE,           "p-P?,n?,zl?,n");  // coord-coord, color, B/BF, style (16-bit intmask)
tokcase(WIDTH_LPRINT, "N");
tokcase(WIDTH_F,  "F,N");
tokcase(WIDTH,    "S,N"
                  "|"
                  "n?,n");
tokcase(WINDOW,   "zs C-C"
                  "|");

tokcase(qb64DISPLAY,   "");
tokcase(qb64DONTBLEND, "n");

     /* event commands */
tokcase(PLAY,     "ZK"
                  "|"
                  "%S");
tokcase(TIMER,    "ZK");
tokcase(KEY,      "ZH"
                  "|"
                  "N,S");

tokcase(RANDOMIZE, "N"
                   "|"
                   ""); // User will be prompted for random seed

    /* file commands */
tokcase(LSET, "V=S");
tokcase(RSET, "V=S");
tokcase(FIELD, "F,%N ZA V");
tokcase(CLOSE, "?%F");

    /* Sound commands */
tokcase(qb64SNDBAL, "N?,N?,N?,N"); // FIXME: omitted elements should be assumed 0, not -1
tokcase(qb64SNDRAW, "N?,N?,n");
tokcase(qb64SNDRAWOPEN, "N");
tokcase(qb64SNDRAWDONE, "");
tokcase(qb64SNDCLOSE, "N");
tokcase(qb64SNDSTOP,  "N");
tokcase(qb64SNDPAUSE, "N");
tokcase(qb64SNDPLAY,  "N");
tokcase(qb64SNDPLAYCOPY, "N?,n");
