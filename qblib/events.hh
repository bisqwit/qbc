#ifndef bqtQBlibEventsHH
#define bqtQBlibEventsHH

#include <utility>

#include "likely.hh"

extern "C" {
    extern bool EventTriggered;
    extern void* B_GetEvent(void* gosub_push) __attribute__((regparm(1)));
    extern void  B_SetEvent(void*);
}

#define B_CHECK_EVENTS() do { __label__ event_end; \
    if(unlikely(EventTriggered)) { \
                                     EventReturn = &&event_end; \
                                     goto B_Event_Dispatch; \
                                 } \
                            event_end:; } while(0)

#endif
