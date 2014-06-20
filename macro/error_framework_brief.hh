//$TOKEN ERR
#include "macro/error_core.hh"
#include "macro/event.hh"
#include "macro/erl.hh"
#include "macro/err.hh"

    /* ONE OF THE THREE MANDATORY ERROR FRAMEWORKS: When ERL is not filled with proper information */
    void B_LibDone();

    void* B_ErrorHandler = nullptr; // Where "ON ERROR" has been set
    void* B_ResumeRepeat = nullptr; // Where "RESUME" will take
    void* B_ResumeIgnore = nullptr; // Where "RESUME NEXT" will take

    struct B_ErrorEv { };
    struct B_ErrorPacket_Brief { void *repeat, *ignore; };

    void* B_ERROR_Init(const B_ErrorPacket_Brief& err)
    {
        B_ERL_VALUE = -1;
        if(!B_ErrorHandler)
        {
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
        B_ResumeRepeat = err.repeat;
        B_ResumeIgnore = err.ignore;
        return B_ErrorHandler;
    }

    #define B_ERR_STMT_BEGIN(Repeat_Label) \
        Repeat_Label: \
        try {

    #define B_ERR_STMT_END(Repeat_Label,Ignore_Label) \
        } \
        catch(const B_ErrorEv&) \
        { \
            static const B_ErrorPacket_Brief err { &&Repeat_Label,&&Ignore_Label }; \
            ErrorPacket = &err; \
            goto B_Error_Dispatch; \
        } Ignore_Label:;

    #define B_ERR_FRAME_SUB_BEGIN() \
            void* EventReturn = nullptr; const B_ErrorPacket_Brief *ErrorPacket = nullptr; \
            if(false) { B_Event_Dispatch: goto *B_GetEvent(EventReturn);   EventReturn = &&B_Event_Dispatch; \
                        B_Error_Dispatch: goto *B_ERROR_Init(*ErrorPacket); EventReturn = &&B_Error_Dispatch; \
                        B_Return_Dispatch: goto *EventReturn; EventReturn = &&B_Return_Dispatch;  }

    #define B_ERR_FRAME_SUB_END()   /*nothing to do */

    #define B_ERR_FRAME_MAIN_BEGIN() \
            void* EventReturn = nullptr; const B_ErrorPacket_Brief *ErrorPacket = nullptr; \
            if(false) { B_Event_Dispatch: goto *B_GetEvent(EventReturn);   EventReturn = &&B_Event_Dispatch; \
                        B_Error_Dispatch: goto *B_ERROR_Init(*ErrorPacket); EventReturn = &&B_Error_Dispatch; \
                        B_Return_Dispatch: goto *EventReturn; EventReturn = &&B_Return_Dispatch;  }

    #define B_ERR_FRAME_MAIN_END()   /*nothing to do */

    void B_ERROR(int code) __attribute__((noreturn));
    void B_ERROR(int code)
    {
        B_ERR_VALUE = code;
        throw B_ErrorEv{};
    }

    #define B_StmtERROR(code) do { B_ERR_VALUE = (code); throw B_ErrorEv{}; } while(0)

    #define ON_ERROR_GOTO(label)    B_ErrorHandler = &&label
    #define ON_ERROR_GOTO_NOWHERE() B_ErrorHandler = nullptr

    void* B_RESUME_Execute(int mode) __attribute__((regparm(1)));
    void* B_RESUME_Execute(int mode)
    {
        if(!B_ResumeIgnore) B_ERROR(20);/* RESUME WITHOUT ERROR*/
        void* result = nullptr;
        switch(mode)
        {
            case 0: result = B_ResumeIgnore; break;
            case 1: result = B_ResumeRepeat; break;
        }
        B_ResumeIgnore = nullptr;
        B_ResumeRepeat = nullptr;
        B_ERR_VALUE = 0;
        B_ERL_VALUE = 0;
        return result;
    }
