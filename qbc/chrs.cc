#include "types.hh"
#include "error.hh"
#include "likely.hh"

const std::string B_FuncCHR_S(long n)
{
    if(unlikely(n < 0 || n > 255)) B_ERROR(5); // illegal function call
    return std::string( std::size_t(1), char(n) );
}
