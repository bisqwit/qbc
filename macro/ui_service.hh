#include <deque>
#include <string>

    // Keep SDL symbols out of programs using only standard streams.
    static void (*B_VideoPump)(bool) = nullptr;
    static std::deque<std::string> B_Keys;
    static void B_ServiceUI(bool force = false)
    {
        if(B_VideoPump) B_VideoPump(force);
    }
