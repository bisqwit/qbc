//$TOKEN    OPTION
#include <cstdio>
    char* B_Error_Msg(int err)
    {
        static char errorbuf[28];
        std::sprintf(errorbuf, "ERROR %d", err);
        return errorbuf;
    }
