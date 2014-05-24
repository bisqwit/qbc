#include "types.hh"
#include "error.hh"

#include "likely.hh"

BAS_INT B_FuncASC(const BAS_STR& s)
{
    if(unlikely(s.empty())) B_ERROR(5); // illegal function call
    return (unsigned char) s[0];
}

