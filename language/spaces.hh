//$TOKEN        SPACE$
//$STR_FUNCTION (N)

#include "macro/likely.hh"

    std::string B_FuncSPACE_S(long n)
    {
        if(unlikely(n < 0)) B_ERROR(5); // illegal function call
        return std::string(n, ' ');
    }
