     /* control commands */
tokcase(EXITDEF,      "");
tokcase(EXITDO,       "");
tokcase(EXITFOR,      "");
tokcase(EXITSUB,      "");
tokcase(EXITFUNCTION, "");
tokcase(RESUME_NEXT,  "");
tokcase(RESUME,       "l");
tokcase(ON_ERROR,     "ZO l");
tokcase(RETURN,       "l");
tokcase(RESTORE,      "l");
tokcase(GOSUB,        "L");
tokcase(GOTO,         "L");

tokcase(ON_PLAY,   "(N) ZG R");
tokcase(ON_KEY,    "(N) ZG R");
tokcase(ON_TIMER,  "(N) ZG R");
