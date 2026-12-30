#include <deque>
#include <string>

    // Keep SDL symbols out of programs using only standard streams.
    static void (*B_VideoPump)(bool) = nullptr;
    static std::deque<std::string> B_Keys;
    static std::deque<unsigned char> B_ScanBytes;
    static void B_PushScan(unsigned code)
    {
        // Most applications use INKEY$ only. Bound the raw queue.
        if(B_ScanBytes.size() == 256) B_ScanBytes.pop_front();
        B_ScanBytes.push_back(code);
    }
    static void B_ServiceUI(bool force = false)
    {
        if(B_VideoPump) B_VideoPump(force);
    }
