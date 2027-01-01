//$TOKEN ON
#include "macro/gosubpush.hh"

    // A module-level handler can interrupt a SUB or FUNCTION. Re-enter
    // QBmain by number, never by jumping to a label in another C++ frame.
    struct B_EventJump { unsigned target; };
    static void (*B_CallEvent)(unsigned) = nullptr;
    static bool (*B_WakeForEvent)() = nullptr;
    static void (*B_ClearTraps)() = nullptr;
