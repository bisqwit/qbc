     /* control commands */
tokcase(EXITDEF,      "");
tokcase(EXITDO,       "");
tokcase(EXITFOR,      "");
tokcase(EXITSUB,      "");
tokcase(EXITFUNCTION, "");
tokcase(STOP,         "");
tokcase(END,          "");
tokcase(RESUMENEXT,   "");
tokcase(RESUME,       "r");
tokcase(ON_ERROR,     "ZO r");
tokcase(RETURN,       "l");
tokcase(RESTORE,      "l");
tokcase(GOSUB,        "L");
tokcase(GOTO,         "L");

tokcase(ON_PLAY,   "(N) ZG R");
tokcase(ON_KEY,    "(N) ZG R");
tokcase(ON_TIMER,  "(N) ZG R");
