#include "types.hh"
#include "error.hh"

#include <cctype>

const std::string B_FuncUCASE_S(const std::string& s)
{
    std::string result = s;
    for(std::size_t a=0; a<result.size(); ++a)
        result[a] = std::toupper(result[a]);
    return result;
}

