#include "types.hh"
#include "error.hh"
#include "likely.hh"

const BAS_STR B_FuncRIGHT_S(const BAS_STR& s, int count)
{
    if(unlikely(count < 0)) B_ERROR(5);
    if((size_t)count >= s.size()) return s;
    return s.substr(s.size()-count, count);
}
