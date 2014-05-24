#include "types.hh"
#include "error.hh"
#include "likely.hh"

const BAS_STR B_FuncMID_S(const BAS_STR& s, int pos, int count)
{
    if(unlikely(pos <= 0 || count < 0)) B_ERROR(5);
    if((size_t)pos > s.size()) return {};
    return s.substr(pos-1, count);
}
