//$TOKEN        SLEEP
//$STATEMENT    n

#include "macro/inkeys.hh"

    void B_StmtSLEEP(double seconds = -1)
    {
        QbTerminalMode mode;
        using Clock = std::chrono::steady_clock;
        auto start  = Clock::now();
        while(seconds<0 || std::chrono::duration<double>(Clock::now()-start).count() < seconds)
            if(B_KeyReady(10)) return;
    }
