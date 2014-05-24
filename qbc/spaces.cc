#include "types.hh"
#include "error.hh"
#include "likely.hh"

const BAS_STR B_FuncSPACE_S(long n)
{
    if(unlikely(n < 0)) B_ERROR(5); // illegal function call
    return BAS_STR(n, ' ');
}
