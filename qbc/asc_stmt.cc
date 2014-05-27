#include "types.hh"
#include "error.hh"

void B_StmtASC(std::string& s, int offset, int n)
{
    std::size_t p = offset-1; // produces unsigned
    if(p >= s.size()) B_ERROR(5); // illegal function call
    if(n < 0 || n > 255) B_ERROR(5); // illegal function call
    s[p] = (char)n;
}

