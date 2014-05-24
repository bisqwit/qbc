#include "types.hh"
#include "error.hh"

const BAS_STR B_FuncRTRIM_S(const BAS_STR& s)
{
    std::size_t q = 0; /* Number of chars to eat */
    while(q < s.size() && (s[s.size()-q-1] == ' '
                        || s[s.size()-q-1] == '\t')) ++q;
    return s.substr(0, s.size()-q);
}

