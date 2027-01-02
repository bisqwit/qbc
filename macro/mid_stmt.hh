#include <algorithm>

    void B_StmtMID_S(std::string& target, int offset, std::optional<int> number, std::string_view input)
    {
        if(offset < 1 || std::size_t(offset) > target.size() || (number && *number < 0)) B_ERROR_ARGS(5,target,offset,number,input);
        const std::size_t offs = offset-1;
        const auto count = number ? std::min({std::size_t(*number), target.size()-offs, input.size()})
                                  : std::min(target.size()-offs, input.size());
        target.replace(offs, count, input, 0, count);
    }
