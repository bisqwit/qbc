//$TOKEN        UCASE$
//$STR_FUNCTION (S)

#include <cctype>

    std::string B_FuncUCASE_S(const std::string& s)
    {
        std::string result = s;
        for(char& c: result) c = std::toupper(c);
        return result;
    }

    std::string B_FuncUCASE_S(std::string&& s)
    {
        for(char& c: s) c = std::toupper(c);
        return std::move(s);
    }
