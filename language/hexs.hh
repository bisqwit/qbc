//$TOKEN        HEX$
//$STR_FUNCTION (N)

#include <sstream>
#include <cmath>

    template<typename T>
    typename std::enable_if<!B_IsFloatType<T>::value, std::string>::type
             B_FuncHEX_S(T n)
    {
        std::ostringstream s;
        s << std::uppercase << std::hex << n;
        return s.str();
    }

    template<typename T>
    typename std::enable_if<B_IsFloatType<T>::value, std::string>::type
             B_FuncHEX_S(T n)
    {
        return B_FuncHEX_S( BAS_OFFS(std::round(n)) );
    }
