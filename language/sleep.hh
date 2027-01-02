//$TOKEN        SLEEP
//$STATEMENT    n

#include "macro/inkeys.hh"
#include "macro/wake_event.hh"

    void B_StmtSLEEP(double seconds = -1)
    {
        B_KeyMode.enable();
        using Clock = std::chrono::steady_clock;
        auto start  = Clock::now();
        const auto buffered=B_Keys.size();
        while(seconds<=0 || std::chrono::duration<double>(Clock::now()-start).count() < seconds)
        {
            bool ready=B_KeyReady(10,true,buffered);
            if(B_WakeForEvent && B_WakeForEvent()) return;
            if(ready) return;
        }
    }
