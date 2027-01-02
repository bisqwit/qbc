//$TOKEN        VAL
//$NUM_FUNCTION (S)

#include "macro/readfrom.hh"

    long double B_FuncVAL(std::string_view s)
    {
        long double result = 0;
        B_ReadGeneric<long double, false>(result, s);
        return result;
    }
