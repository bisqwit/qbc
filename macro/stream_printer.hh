#include "macro/printstreambase.hh"

    // No printer backend is configured. Do not silently redirect to stdout.
    [[noreturn]] PrintStreamBase& GET_PRINTER()
    {
        B_ERROR(68); // Device unavailable
    }
