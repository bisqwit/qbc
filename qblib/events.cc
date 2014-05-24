#include "events.hh"
#include "gosub.hh"
#include "likely.hh"

void* EventPointer   = nullptr;
bool  EventTriggered = false;

void B_SetEvent(void* ptr)
{
    EventPointer   = ptr;
    EventTriggered = true;
}

void* B_GetEvent(void* gosub_push)
{
    if(likely(gosub_push))
        B_GOSUB_Push(gosub_push);

    void* result = EventPointer;

    EventTriggered = false;

    return result;
}

