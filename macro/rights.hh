#include <string_view>

    std::string_view B_FuncRIGHT_S(std::string_view s, long count)
    {
        if(count < 0) B_ERROR_ARGS(5,s,count);
        return std::size_t(count) >= s.size() ? s : s.substr(s.size()-count);
    }
