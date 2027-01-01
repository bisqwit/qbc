//$TOKEN REM
#include "macro/error_core.hh"
#include "macro/event.hh"

    /* ONE OF THE THREE MANDATORY ERROR FRAMEWORKS: When RESUME is NOT supported */

    // In this version, no BASIC statement handler is installed.
    // B_ErrorEv still unwinds native primitives to the main catch.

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

    #define ON_ERROR_GOTO(label)    B_ERROR(73) /* Advanced feature unavailable */
    #define ON_ERROR_GOTO_NOWHERE()

    #define B_RESUME_Execute(n)     (B_ERROR(20),nullptr) /* Resume without error */
