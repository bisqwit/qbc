//$TOKEN        STR$
//$STR_FUNCTION (N)

#include <sstream>

    template<typename T>
    std::string B_FuncSTR_S(T n)
    {
        std::ostringstream s;
        s << ' ' << n;
        return s.str();
    }

//$TOKEN        _STR$
//$STR_FUNCTION (N)

#include <sstream>

    template<typename T>
    std::string B_Func_STR_S(T n) // _STR$ = STR$ without leading space
    {
        std::ostringstream s;
        s << n;
        return s.str();
    }
