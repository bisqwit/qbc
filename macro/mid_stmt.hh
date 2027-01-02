#include "macro/writable_string.hh"
#include <algorithm>
#include <cstring>
#include <optional>

    template<B_WritableString String>
    void B_StmtMID_S(String& target, int offset, std::optional<int> number, std::string_view input)
    {
        if(offset < 1 || std::size_t(offset) > target.size() || (number && *number < 0)) B_ERROR_ARGS(5,target,offset,number,input);
        const std::size_t offs = offset-1;
        const auto count = number ? std::min({std::size_t(*number), target.size()-offs, input.size()})
                                  : std::min(target.size()-offs, input.size());
        if(count) std::memmove(target.data()+offs, input.data(), count);
    }
