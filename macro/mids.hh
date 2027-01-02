#include <optional>
#include <string_view>

    template<typename T>
    inline auto B_FuncMID_S(T&& ss, int pos, std::optional<int> count = std::nullopt)
        requires std::convertible_to<std::decay_t<T>, std::string_view>
    {
        std::string_view s(ss);
        if(pos <= 0 || (count && *count < 0)) B_ERROR_ARGS(5,s,pos,count);
        std::size_t p = pos-1;
        /*if constexpr(std::is_same_v<std::string&&, T>)
        {
            if(p >= s.size()) return std::string{};
            if(count && std::size_t(*count) < s.size()-p) ss.erase(p + *count);
            ss.erase(0, p);
            return ss;
        }
        else*/
        {
            if(p >= s.size()) return std::string_view{};
            return count ? s.substr(p, *count) : s.substr(p);
        }
    }
