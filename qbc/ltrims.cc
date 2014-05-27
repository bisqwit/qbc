#include "types.hh"
#include "error.hh"

const std::string B_FuncLTRIM_S(const std::string& s)
{
    std::size_t p = 0;
    while(p < s.size() && (s[p] == ' ' || s[p] == '\t')) ++p;
    return s.substr(p);
}

