#include "types.hh"
#include "error.hh"
#include "likely.hh"

const BAS_STR B_FuncSTRING_S(long n, const BAS_STR& s)
{
    if(unlikely(s.empty())) B_ERROR(5); // illegal function call
    return BAS_STR(n, s[0]);
}

const BAS_STR B_FuncSTRING_S(long n, int i)
{
    if(unlikely(i < 0 || i > 255)) B_ERROR(5); // illegal function call
    return BAS_STR(n, (char) i);
}
