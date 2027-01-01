#include "macro/ui_service.hh"
#include <atomic>
#include <chrono>
#include <thread>

    // The worker never touches BASIC, input, video or audio state.
    // The atomic is just a coalescing wakeup, not a data publication.
    static std::atomic<bool> B_TickDue{false};
    static void (*B_DispatchTraps)() = nullptr;
    static void B_StartTicks()
    {
        struct Ticker
        {
            std::atomic<bool> stop{false};
            std::thread worker{[this] {
                while(!stop.load(std::memory_order_relaxed))
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(5));
                    B_TickDue.store(true,std::memory_order_relaxed);
                }
            }};
            ~Ticker() { stop.store(true,std::memory_order_relaxed); worker.join(); }
        };
        static Ticker ticker;
        B_TickDue.store(true,std::memory_order_relaxed);
    }
    static void B_RunTick()
    {
        B_TickDue.exchange(false,std::memory_order_relaxed);
        B_ServiceUI();
        if(B_DispatchTraps) B_DispatchTraps();
    }
    #define B_STATEMENT() do { if(B_TickDue.load(std::memory_order_relaxed)) B_RunTick(); } while(0)
