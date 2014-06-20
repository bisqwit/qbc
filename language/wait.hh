//$TOKEN        WAIT
//$STATEMENT    N,N,n

#include "language/inp.hh"

#include <sched.h> // for sched_yield()

    void B_StmtWAIT(int port, int andvalue, int xorvalue=0)
    {
        for(;;)
        {
            int value = (B_FuncINP(port) & andvalue) ^ xorvalue;
            if(value != 0) break;
            sched_yield();
        }
    }
