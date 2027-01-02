//$TOKEN        HEX$
//$STR_FUNCTION (N)

#include <sstream>
#include <cmath>

    template<typename T>
    typename std::enable_if<!std::is_floating_point<T>::value, std::string>::type
             B_FuncHEX_S(T n)
    {
        std::ostringstream s;
        s << std::uppercase << std::hex << n;
        return s.str();
    }

    template<typename T>
    typename std::enable_if<std::is_floating_point<T>::value, std::string>::type
             B_FuncHEX_S(T n)
    {
        return B_FuncHEX_S( BAS_OFFS(std::round(n)) );
    }

//$TOKEN        OCT$
//$STR_FUNCTION (N)

#include <sstream>
#include <cmath>

    template<typename T>
    typename std::enable_if<!std::is_floating_point<T>::value, std::string>::type
             B_FuncOCT_S(T n)
    {
        std::ostringstream s;
        s << std::oct << n;
        return s.str();
    }

    template<typename T>
    typename std::enable_if<std::is_floating_point<T>::value, std::string>::type
             B_FuncOCT_S(T n)
    {
        return B_FuncOCT_S( BAS_OFFS(std::round(n)) );
    }

//$TOKEN        _BIN$
//$STR_FUNCTION (N)

#include <type_traits>
#include <cmath>

    template<typename T>
    inline typename std::enable_if<!std::is_floating_point<T>::value,std::string>::type
           B_Func_BIN_S(T n)
    {
        std::string result;
        // Shift an unsigned value, including for the most negative integer.
        using U = std::make_unsigned_t<T>;
        U i = static_cast<U>(n);
        do {
            result.insert(std::size_t(0), std::size_t(1), char('0' + (i&1)));
            i >>= 1;
        } while(i);
        return result;
    }

    template<typename T>
    typename std::enable_if<std::is_floating_point<T>::value, std::string>::type
             B_Func_BIN_S(T n)
    {
        return B_Func_BIN_S( BAS_OFFS(std::round(n)) );
    }
