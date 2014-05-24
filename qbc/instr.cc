#include "types.hh"
#include "error.hh"
#include "likely.hh"

int B_FuncINSTR(int pos, const BAS_STR& haystack, const BAS_STR& needle)
{
    if(unlikely(pos < 0)) B_ERROR(5);
    BAS_STR::size_type p = haystack.find(needle, pos-1);
    if(p == haystack.npos)
        return needle.empty() && std::size_t(pos) <= haystack.size() ? pos : 0;
    return p+1;
}

int B_FuncINSTR(         const BAS_STR& haystack, const BAS_STR& needle)
{
    return B_FuncINSTR(1, haystack, needle);
}
