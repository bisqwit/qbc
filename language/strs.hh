//$TOKEN        STR$
//$STR_FUNCTION (N)

#include <sstream>

    template<typename T>
    typename std::enable_if<!B_IsFloatType<T>::value, std::string>::type
             B_FuncSTR_S(T n)
    {
        return " " + std::to_string(n);
    }

    template<typename T>
    typename std::enable_if<B_IsFloatType<T>::value, std::string>::type
             B_FuncSTR_S(T n)
    {
        std::ostringstream s;
        s << ' ' << n;
        return s.str();
    }
