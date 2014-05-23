#include "bstringfun.hh"
#include "basfun.hh"
#include "error.hh"

#include <sstream>

const BAS_STR B_FuncSTRING_S(long n, const BAS_STR& s)
{
    if(s.empty()) B_ERROR(5); // illegal function call
    return BAS_STR(n, s[0]);
}

const BAS_STR B_FuncSTRING_S(long n, int i)
{
    if(i < 0 || i > 255) B_ERROR(5); // illegal function call
    return BAS_STR(n, (char) i);
}

const BAS_STR B_FuncSPACE_S(long n)
{
    if(n < 0) B_ERROR(5); // illegal function call
    return BAS_STR(n, ' ');
}

const BAS_STR B_FuncCHR_S(long n)
{
    if(n < 0 || n > 255) B_ERROR(5); // illegal function call
    return std::string( std::size_t(1), char(n) );
}

const BAS_STR B_FuncSTR_S(BAS_DBL d)   { return BasSTRs(d); }
const BAS_STR B_FuncSTR_S(BAS_BYTE i)  { return " " + std::to_string(i); }
const BAS_STR B_FuncSTR_S(BAS_INT  i)  { return " " + std::to_string(i); }
const BAS_STR B_FuncSTR_S(BAS_LNG  i)  { return " " + std::to_string(i); }
const BAS_STR B_FuncSTR_S(BAS_UBYTE i) { return " " + std::to_string(i); }
const BAS_STR B_FuncSTR_S(BAS_UINT  i) { return " " + std::to_string(i); }
const BAS_STR B_FuncSTR_S(BAS_ULONG i) { return " " + std::to_string(i); }

const BAS_STR B_FuncHEX_S(BAS_DBL d)   { return B_FuncHEX_S( (BAS_LNG) BasCLNG(d)); }
const BAS_STR B_FuncHEX_S(BAS_BYTE i)  { std::stringstream s;  s << std::uppercase << std::hex << (long)i; return s.str(); }
const BAS_STR B_FuncHEX_S(BAS_INT  i)  { std::stringstream s;  s << std::uppercase << std::hex << (long)i; return s.str(); }
const BAS_STR B_FuncHEX_S(BAS_LNG  i)  { std::stringstream s;  s << std::uppercase << std::hex << (long)i; return s.str(); }
const BAS_STR B_FuncHEX_S(BAS_UBYTE i) { std::stringstream s;  s << std::uppercase << std::hex << (unsigned long)i; return s.str(); }
const BAS_STR B_FuncHEX_S(BAS_UINT  i) { std::stringstream s;  s << std::uppercase << std::hex << (unsigned long)i; return s.str(); }
const BAS_STR B_FuncHEX_S(BAS_ULONG i) { std::stringstream s;  s << std::uppercase << std::hex << (unsigned long)i; return s.str(); }


BAS_INT B_FuncASC(const BAS_STR& s)
{
    if(s.empty()) B_ERROR(5); // illegal function call
    return (unsigned char) s[0];
}

int B_FuncINSTR(         const std::string& haystack, const std::string& needle)
{
    return B_FuncINSTR(1, haystack, needle);
}

int B_FuncINSTR(int pos, const std::string& haystack, const std::string& needle)
{
    if(pos < 0) B_ERROR(5);
    std::string::size_type p = haystack.find(needle, pos-1);
    if(p == haystack.npos)
        return needle.empty() && pos <= haystack.size() ? pos : 0;
    return p+1;
}

BAS_INT B_ASC_MID(const BAS_STR& s, int offset)
{
    std::size_t p = offset-1; // produces unsigned
    if(p >= s.size()) B_ERROR(5); // illegal function call
    return (unsigned char) s [ p ];
}

void B_StmtASC(BAS_STR& s, int offset, int n)
{
    std::size_t p = offset-1; // produces unsigned
    if(p >= s.size()) B_ERROR(5); // illegal function call
    if(n < 0 || n > 255) B_ERROR(5); // illegal function call
    s[p] = (char)n;
}
