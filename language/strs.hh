//$TOKEN        STR$
//$STR_FUNCTION (N)

#include <sstream>
#include <string>

    template<typename T>
    std::string B_FuncSTR_S(T n)
    {
        std::ostringstream s;
        s << +n; // promote byte types before streaming
        auto result = s.str();
        if(!result.empty() && result.front() != '-') result.insert(0, 1, ' ');
        return result;
    }

//$TOKEN        _STR$
//$STR_FUNCTION (N)

//#include <sstream>
#include <string>

    template<typename T>
    std::string B_Func_STR_S(T n) // _STR$ = STR$ without leading space
    {
        return std::to_string(n);/*
        std::ostringstream s;
        s << n;
        return s.str();*/
    }
