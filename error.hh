#ifndef B_ERROR_INCLUDED
#include "dprintf.hh"
#define B_ERROR(n) dprintf(dp_errors, "Internal Error %d\n", n);
#endif
