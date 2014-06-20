#include <sys/time.h>
#include "macro/times_dates.hh"

    std::string B_FuncDATE_S()
    {
        // mm-dd-yyyy
        std::time_t t = std::time(0);
        char Buf[512];
        std::strftime(Buf, 512, "%m-%d-%Y", std::localtime(&t));
        return Buf;
    }
