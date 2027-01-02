#include <string_view>

    std::string_view B_FuncLEFT_S(std::string_view s, long count)
    {
        if(count < 0) B_ERROR_ARGS(5,s,count);
        return s.substr(0, count);
    }
