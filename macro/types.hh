//$TOKEN INTEGER

#include <cstdint>
#include <type_traits>
#include <limits>
#include <string>
#include <string_view>

    typedef std::int_least8_t   BAS_BYTE;
    typedef std::uint_least8_t  BAS_UBYTE;
    typedef std::int_least16_t  BAS_INT;
    typedef std::int_least32_t  BAS_LNG;
    typedef std::uint_least16_t BAS_UINT;
    typedef std::uint_least32_t BAS_ULONG;
    typedef std::int_least64_t  BAS_OFFS;
    typedef std::uint_least64_t BAS_UOFFS;

    typedef float BAS_SNG;
    typedef double BAS_DBL;
    typedef long double BAS_FLT;
