//$TOKEN REM
#include "macro/error_core.hh"
#include "macro/event.hh"
#include "macro/erl.hh"
#include "macro/err.hh"

    /* ONE OF THE THREE MANDATORY ERROR FRAMEWORKS: When RESUME is NOT supported */
    void B_LibDone();

    // In this version, there is no error handler.

    void B_ERROR_Init() __attribute__((noreturn));
    void B_ERROR_Init()
    {
        B_ERL_VALUE = -1;

        constexpr BAS_INT NumMessages = sizeof(ErrorMessages) / sizeof(*ErrorMessages);
        int code = B_ERR_VALUE;
        if(code < 1
        || code > NumMessages
        || !ErrorMessages[code-1]) code = 21; // Unprintable error

        std::fprintf(stderr, "%s (error %d)\n", ErrorMessages[code-1], (int)B_ERR_VALUE);

        //B_StmtSYSTEM(code);
        B_LibDone();

        B_Error_Terminate();
    }

    #define B_ERR_FRAME_SUB_BEGIN() \
            void* EventReturn = nullptr; \
            if(false) { B_Event_Dispatch: goto *B_GetEvent(EventReturn);   EventReturn = &&B_Event_Dispatch; \
                        B_Return_Dispatch: goto *EventReturn; EventReturn = &&B_Return_Dispatch; }

    #define B_ERR_FRAME_SUB_END()   /*nothing to do */

    #define B_ERR_FRAME_MAIN_BEGIN() \
            void* EventReturn = nullptr; \
            if(false) { B_Event_Dispatch: goto *B_GetEvent(EventReturn); EventReturn = &&B_Event_Dispatch; \
                        B_Return_Dispatch: goto *EventReturn; EventReturn = &&B_Return_Dispatch;  }

    #define B_ERR_FRAME_MAIN_END()  /*nothing to do */

    void B_ERROR(int code) __attribute__((noreturn));
    void B_ERROR(int code)
    {
        B_ERR_VALUE = code;
        B_ERROR_Init();
        // should not reach here!
        std::abort();
    }

    /* This function (B_StmtERROR() is only invoked when B_NO_ERROR_HANDLING is in effect). */
    /* Normally, B_StmtERROR is a macro that sets B_ERR_VALUE and throws. */
    #define B_StmtERROR B_ERROR

    #define ON_ERROR_GOTO(label)    B_ERROR(73) /* Advanced feature unavailable */
    #define ON_ERROR_GOTO_NOWHERE()

    #define B_RESUME_Execute(n)     (B_ERROR(20),nullptr) /* Resume without error */
