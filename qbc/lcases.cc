#include "types.hh"
#include "error.hh"

#include <cctype>

const BAS_STR B_FuncLCASE_S(const BAS_STR& s)
{
    BAS_STR result = s;
    for(std::size_t a=0; a<result.size(); ++a)
        result[a] = std::tolower(result[a]);
    return result;
}

