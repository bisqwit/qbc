//$TOKEN EXIT

#ifndef B_STATEMENT
#define B_STATEMENT() ((void)0)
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
#ifdef B_HAS_KEY_MODE
        B_KeyMode.restore();
#endif
#ifdef B_HAS_TERMINAL
        B_Attrs.restore();
#endif
#ifdef QBC_HAS_FILES
        if(int error = B_CloseAll())
        {
            std::fprintf(stderr, "%s\n", B_Error_Msg(error));
            std::exit(1);
        }
#endif
    }

#ifndef B_RETURN_FRAME
#define B_RETURN_FRAME()
#endif
