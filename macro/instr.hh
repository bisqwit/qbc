#include <string_view>

    int B_FuncINSTR(int pos, std::string_view haystack, std::string_view needle)
    {
        if(pos < 0) [[unlikely]] B_ERROR_ARGS(5,pos,haystack,needle);
        auto p = haystack.find(needle, pos-1);
        if(p == haystack.npos)
            return needle.empty() && std::size_t(pos) <= haystack.size() ? pos : 0;
        return p+1;
    }
