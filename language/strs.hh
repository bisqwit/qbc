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
