#include "types.hh"
#include "error.hh"
#include "likely.hh"

const std::string B_FuncRIGHT_S(const std::string& s, int count)
{
    if(unlikely(count < 0)) B_ERROR(5);
    if((size_t)count >= s.size()) return s;
    return s.substr(s.size()-count, count);
}
