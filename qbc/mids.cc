#include "types.hh"
#include "error.hh"
#include "likely.hh"

const BAS_STR B_FuncMID_S(const BAS_STR& s, int pos, int count)
{
    if(unlikely(pos <= 0 || count < 0)) B_ERROR(5);
    if((size_t)pos > s.size()) return {};
    return s.substr(pos-1, count);
}

void B_StmtMID_S(std::string& target, int offset, int number, const std::string& input)
{
    if(offset <= 0 || number < 0 || offset+number > target.size()) B_ERROR(5); // illegal function call
    target.replace(offset-1, number, input);
}
