//$TOKEN        HEX$
//$STR_FUNCTION (N)

#include <sstream>
#include <cmath>

    template<typename T>
    std::string B_FuncHEX_S(T n)
    {
        if constexpr(std::is_floating_point_v<T>)
            return B_FuncHEX_S(BAS_OFFS(std::round(n)));
        else
        {
            std::ostringstream s;
            s << std::uppercase << std::hex << n;
            return s.str();
        }
    }

//$TOKEN        OCT$
//$STR_FUNCTION (N)

#include <sstream>
#include <cmath>

    template<typename T>
    std::string B_FuncOCT_S(T n)
    {
        if constexpr(std::is_floating_point_v<T>)
            return B_FuncOCT_S(BAS_OFFS(std::round(n)));
        else
        {
            std::ostringstream s;
            s << std::oct << n;
            return s.str();
        }
    }

//$TOKEN        _BIN$
//$STR_FUNCTION (N)

#include <type_traits>
#include <cmath>

    template<typename T>
    std::string B_Func_BIN_S(T n)
    {
        if constexpr(std::is_floating_point_v<T>)
            return B_Func_BIN_S(BAS_OFFS(std::round(n)));
        else if constexpr(std::is_same_v<T, bool>)
            return n ? "1" : "0";
        else
        {
            std::string result;
            // Shift an unsigned value, including for the most negative integer.
            auto i = static_cast<std::make_unsigned_t<T>>(n);
            do {
                result.insert(result.begin(), char('0' + (i&1)));
                i >>= 1;
            } while(i);
            return result;
        }
    }
