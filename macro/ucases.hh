#include <cctype>

    inline std::string B_FuncUCASE_S(std::string s)
    {
        for(char& c: s) c = char(std::toupper(static_cast<unsigned char>(c)));
        return s;
    }
