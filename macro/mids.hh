#include <optional>
#include <string_view>

    std::string_view B_FuncMID_S(std::string_view s, int pos, std::optional<int> count = {})
    {
        if(pos <= 0 || (count && *count < 0)) B_ERROR_ARGS(5,s,pos,count);
        const std::size_t start = pos-1;
        if(start >= s.size()) return {};
        return s.substr(start, count ? std::size_t(*count) : s.npos);
    }
