//$TOKEN REM
#include "macro/error_core.hh"
#include "macro/event.hh"

    /* ONE OF THE THREE MANDATORY ERROR FRAMEWORKS: When RESUME is NOT supported */

    // In this version, there is no error handler.

    extern "C" { void B_Error_Init() __attribute__((noreturn)); }
    #define B_ERROR(code) B_RaiseError((code),__FILE__,__LINE__,__func__)
    void B_Error_Init()
    {
        std::fprintf(stderr, "%s\n", B_Error_Msg(B_ERR_VALUE));

        //B_StmtSYSTEM(code);
        B_Error_Terminate();
    }

    #define B_ERR_FRAME_SUB_BEGIN() \
            void* EventReturn = nullptr; \
            if(false) { B_Event_Dispatch: goto *B_GetEvent(EventReturn); /*EventReturn = &&B_Event_Dispatch;*/ \
                        B_Return_Dispatch: goto *EventReturn; /*EventReturn = &&B_Return_Dispatch;*/ }

    #define B_ERR_FRAME_SUB_END()   /*nothing to do */

    #define B_ERR_FRAME_MAIN_BEGIN() \
            void* EventReturn = nullptr; \
            if(false) { B_Event_Dispatch: goto *B_GetEvent(EventReturn); /*EventReturn = &&B_Event_Dispatch;*/ \
                        B_Return_Dispatch: goto *EventReturn; /*EventReturn = &&B_Return_Dispatch;*/  }

    #define B_ERR_FRAME_MAIN_END()  /*nothing to do */

    [[noreturn]] static void B_RaiseError(int code,const char* file,unsigned line,const char* function)
    {
        B_RecordError(code,file,line,function);
        B_Error_Init();
        // should not reach here!
        std::abort();
    }

    #define ON_ERROR_GOTO(label)    B_ERROR(73) /* Advanced feature unavailable */
    #define ON_ERROR_GOTO_NOWHERE()

    #define B_RESUME_Execute(n)     (B_ERROR(20),nullptr) /* Resume without error */
