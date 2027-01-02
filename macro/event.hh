//$TOKEN ON
#include "macro/gosubpush.hh"
#include "macro/wake_event.hh"
#define QBC_HAS_EVENTS

    // A module-level handler can interrupt a SUB or FUNCTION. Re-enter
    // QBmain by number, never by jumping to a label in another C++ frame.
    struct B_EventJump { unsigned target; };
    [[maybe_unused]] static void (*B_CallEvent)(unsigned) = nullptr;
    [[maybe_unused]] static void (*B_ClearTraps)() = nullptr;
