#include "macro/event.hh"
#include "macro/tick.hh"

    struct B_Trap
    {
        unsigned target = 0;
        int state = -1; // OFF discards, STOP remembers, ON dispatches
        bool pending = false, busy = false;

        bool armed() const { return B_CallEvent && target && state>=0; }
        bool ready() const { return armed() && state>0 && pending && !busy; }
        void signal()
        {
            if(armed()) pending = true;
            if(ready()) B_TickDue.store(true,std::memory_order_relaxed);
        }
        void bind(unsigned id) { target=id; pending=false; }
        void control(int mode)
        {
            state=mode;
            if(mode<0) pending=false;
            if(ready()) B_TickDue.store(true,std::memory_order_relaxed);
        }
        void invoke()
        {
            struct Guard
            {
                B_Trap& trap;
                std::size_t depth = GosubStack.size();
                ~Guard()
                {
                    if(GosubStack.size()>depth) GosubStack.resize(depth);
                    trap.busy=false;
                    B_TickDue.store(true,std::memory_order_relaxed);
                }
            } guard{*this};
            pending=false;
            busy=true;
            B_CallEvent(target);
        }
    };
    static B_Trap B_KeyTraps[32], B_TimerTrap, B_PlayTrap;
    static void (*B_ReadTrapKeys)() = nullptr;
    static void (*B_CheckTimer)() = nullptr;
    static void (*B_CheckPlay)() = nullptr;

    static B_Trap* B_NextTrap()
    {
        if(B_ReadTrapKeys) B_ReadTrapKeys();
        if(B_CheckTimer) B_CheckTimer();
        if(B_CheckPlay) B_CheckPlay();
        for(auto& trap:B_KeyTraps) if(trap.ready()) return &trap;
        if(B_TimerTrap.ready()) return &B_TimerTrap;
        if(B_PlayTrap.ready()) return &B_PlayTrap;
        return nullptr;
    }

    static void B_EnableTraps()
    {
        if(!B_CallEvent) return;
        B_DispatchTraps=[] { if(auto* t=B_NextTrap()) t->invoke(); };
        B_WakeForEvent=[] { return B_NextTrap()!=nullptr; };
        B_ClearTraps=[] {
            for(auto& t:B_KeyTraps) t={};
            B_TimerTrap={};
            B_PlayTrap={};
            B_ReadTrapKeys=B_CheckTimer=B_CheckPlay=nullptr;
            B_KeyActive=false;
            B_DispatchTraps=nullptr;
            B_WakeForEvent=nullptr;
        };
        B_StartTicks();
    }
