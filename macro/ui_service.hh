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

    // The logical keyboard is separate from the port 60h byte stream.
    static bool (*B_KeyHook)(unsigned,unsigned) = nullptr;
    static void (*B_RedrawKeys)() = nullptr;
    static bool B_KeyActive = false, B_HasMacros = false;
    static void B_ExtendedKey(unsigned code)
    {
        B_Keys.push_back(std::string{char(0),char(code)});
    }
