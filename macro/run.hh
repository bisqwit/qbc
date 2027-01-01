#include "language/clear.hh"
#include "macro/data.hh"

    // A restart is a nonlocal transfer, distinct from a BASIC error.
    struct B_RunRequest { unsigned target; };

    void B_RunReset()
    {
        if(B_ERR_VALUE) B_RESUME_Execute(0);
        B_StmtCLEAR<false>();
        B_DataPtr = 0;
    }
