#include "macro/traps.hh"
#include <cmath>

    using B_TimerClock = std::chrono::steady_clock;
    static std::chrono::seconds B_TimerPeriod{1};
    static B_TimerClock::time_point B_NextTimer;

    static void B_UpdateTimer()
    {
        if(!B_TimerTrap.armed()) return;
        auto now=B_TimerClock::now();
        if(now<B_NextTimer) return;
        // Preserve the phase and coalesce elapsed periods into one event.
        B_NextTimer+=B_TimerPeriod*(1+(now-B_NextTimer)/B_TimerPeriod);
        B_TimerTrap.signal();
    }
    void B_OnTimer(double seconds,unsigned target)
    {
        seconds=std::nearbyint(seconds);
        if(!(seconds>=1 && seconds<=86400)) B_ERROR(5);
        B_TimerPeriod=std::chrono::seconds(int(seconds));
        B_NextTimer=B_TimerClock::now()+B_TimerPeriod;
        B_TimerTrap.bind(target);
        B_CheckTimer=B_UpdateTimer;
        if(target) B_EnableTraps();
    }
    void B_TimerControl(int mode)
    {
        if(B_TimerTrap.state<0 && mode>=0) B_NextTimer=B_TimerClock::now()+B_TimerPeriod;
        else B_UpdateTimer();
        B_TimerTrap.control(mode);
    }
