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

    /* A helper function to make sure at least one operand in string+string is an std::string. */
    template<typename T>
    inline auto MakeString(T&& s)
    {
        if constexpr(std::is_same_v<std::decay_t<T>, std::string>)
            return std::forward<T>(s);
        else
            return std::string(s);
    }
