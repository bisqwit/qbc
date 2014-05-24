#include "types.hh"
#include "error.hh"

const BAS_STR B_FuncLTRIM_S(const BAS_STR& s)
{
    std::size_t p = 0;
    while(p < s.size() && (s[p] == ' ' || s[p] == '\t')) ++p;
    return s.substr(p);
}

