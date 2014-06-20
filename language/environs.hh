//$TOKEN        ENVIRON$
//$STR_FUNCTION (S)

#include <cstdlib> // getenv

    std::string B_FuncENVIRON_S(const std::string& key)
    {
        auto s = std::getenv(key.c_str());
        return s ? s : "";
    }


//$TOKEN        ENVIRON$
//$STR_FUNCTION (N)

#include <unistd.h> // environ

    std::string B_FuncENVIRON_S(int index) // Note: In QuickBASIC, the valid range for this parameter is 1-255.
    {
        if(index <= 0) B_ERROR(5); // illegal function call
        auto p = environ;
        for(; index > 1 && *p; --index) ++p;
        return *p ? *p : "";
    }
