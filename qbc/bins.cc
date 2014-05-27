#include "types.hh"
#include "error.hh"

const std::string B_FuncqbcBIN_S(BAS_LNG  i)
{
    if(i < 0) return "-" + B_FuncqbcBIN_S( BAS_ULONG(-i) );
    return B_FuncqbcBIN_S( BAS_ULONG(i) );
}

const std::string B_FuncqbcBIN_S(BAS_ULONG i)
{
    std::string result;
    do {
        result.insert(std::size_t(0), std::size_t(1), char('0' + (i&1)));
        i >>= 1;
    } while(i);
    return result;
}

