#include "types.hh"
#include "error.hh"

#include <cctype>

const std::string B_FuncLCASE_S(const std::string& s)
{
    std::string result = s;
    for(std::size_t a=0; a<result.size(); ++a)
        result[a] = std::tolower(result[a]);
    return result;
}

