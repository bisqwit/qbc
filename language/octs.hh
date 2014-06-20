//$TOKEN        OCT$
//$STR_FUNCTION (N)

#include <sstream>
#include <cmath>

    template<typename T>
    typename std::enable_if<!B_IsFloatType<T>::value, std::string>::type
             B_FuncOCT_S(T n)
    {
        std::ostringstream s;
        s << std::oct << n;
        return s.str();
    }

    template<typename T>
    typename std::enable_if<B_IsFloatType<T>::value, std::string>::type
             B_FuncOCT_S(T n)
    {
        return B_FuncOCT_S( BAS_OFFS(std::round(n)) );
    }
