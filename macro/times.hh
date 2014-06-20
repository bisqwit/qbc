#include <sys/time.h>
#include "macro/times_dates.hh"

    std::string B_FuncTIME_S()
    {
        // hh:mm:ss
        std::time_t t = std::time(0);
        char Buf[512];
        std::strftime(Buf, 512, "%H:%M:%S", std::localtime(&t));
        return Buf;
    }
