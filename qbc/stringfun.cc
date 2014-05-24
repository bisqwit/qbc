#include <cctype>

#include "stringfun.hh"
#include "error.hh"


void B_StmtLSET(std::string& result, const std::string& input)
{
    std::size_t copy_length = std::min( result.size(), input.size() );
    std::size_t pad_length  = std::max( result.size(), input.size() );

    result.replace(0, copy_length, input, 0, copy_length);
    result.replace(copy_length, pad_length-copy_length, pad_length-copy_length, ' ');
}

void B_StmtRSET(std::string& result, const std::string& input)
{
    std::size_t copy_length = std::min( result.size(), input.size() );
    std::size_t pad_length  = std::max( result.size(), input.size() );

    result.replace(pad_length-copy_length, copy_length, input, 0, copy_length);
    result.replace(0, pad_length-copy_length, pad_length-copy_length, ' ');

}

void B_StmtMID_S(std::string& target, int offset, int number, const std::string& input)
{
    if(offset <= 0 || number < 0 || offset+number > target.size()) B_ERROR(5); // illegal function call
    target.replace(offset-1, number, input);
}
