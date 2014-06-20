//$TOKEN ON

#include "macro/likely.hh"
#include "macro/gosubpush.hh"

    void* EventPointer   = nullptr;
    bool  EventTriggered = false;

    void B_SetEvent(void* ptr)
    {
        EventPointer   = ptr;
        EventTriggered = true;
    }

    void* B_GetEvent(void* gosub_push) __attribute__((regparm(1)));
    void* B_GetEvent(void* gosub_push)
    {
        if(likely(gosub_push))
            B_GOSUB_Push(gosub_push);

        void* result = EventPointer;

        EventTriggered = false;

        return result;
    }

    #define B_CHECK_EVENTS(event_end) do { \
        if(unlikely(EventTriggered)) { \
                                         EventReturn = &&event_end; \
                                         goto B_Event_Dispatch; \
                                     } \
                                event_end:; } while(0)
