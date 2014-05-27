#include "types.hh"
#include "error.hh"
#include "likely.hh"

BAS_INT B_ASC_MID(const std::string& s, int offset)
{
    std::size_t p = offset-1; // produces unsigned
    if(unlikely(p >= s.size())) B_ERROR(5); // illegal function call
    return (unsigned char) s [ p ];
}

