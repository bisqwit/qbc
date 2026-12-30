//$TOKEN EXIT

#ifndef B_UI_TICK
#define B_UI_TICK() ((void)0)
#endif

    void B_LibInit(int argc, char** argv)
    {
#ifdef CMDLINE_REQUIRED
        for(int a=1; a<argc; ++a) { if(a>1) B_CmdLine += ' '; B_CmdLine += argv[a]; }
#else
        // Suppress compiler warning about unused parameters
        argc = argc;
        argv = argv;
#endif
    }

    void B_LibDone()
    {
#ifdef B_HAS_TERMINAL
        B_Attrs.restore();
#endif
    }
