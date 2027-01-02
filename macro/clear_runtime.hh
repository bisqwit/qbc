//$MACRO ClearRuntime
    // Selected after all other snippets, so CLEAR only resets active subsystems.
    void B_CLEAR(int /*ds_size*/,int,int /*ss_size*/, bool in_sub)
    {
        if(in_sub)
        {
            B_ERROR(5);
            // QuickBASIC throws "illegal function call"
            // if CLEAR called from inside a SUB. Not sure why.
        }

        // ds_size and ss_size are ignored.

#ifdef QBC_HAS_GOSUB
        GosubStack.clear();
#endif
#ifdef QBC_HAS_EVENTS
        if(B_ClearTraps) B_ClearTraps();
#endif
#ifdef QBC_HAS_PLAY
        ResetPlayState();
#endif
#ifdef QBC_HAS_FILES
        if(int error = B_CloseAll()) B_ERROR(error);
#endif

        ON_ERROR_GOTO_NOWHERE();

        /* If within an error handler right now, do "resume next". */
        if(B_ERR_VALUE) B_RESUME_Execute(0);
    }
