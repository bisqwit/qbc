//$TOKEN        LCASE$
//$STR_FUNCTION (S)

#include <cctype>

    std::string B_FuncLCASE_S(const std::string& s)
    {
        std::string result = s;
        for(char& c: result) c = std::tolower(c);
        return result;
    }

    std::string B_FuncLCASE_S(std::string&& s)
    {
        for(char& c: s) c = std::tolower(c);
        return std::move(s);
    }
