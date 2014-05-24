#include <cmath>

#include "error.hh"

long long int B_FuncCINT(long double a)
{
    if(a > 32767 || a < -32768) { B_ERROR(6); /* OVERFLOW */ }
    return (long long int)std::floor(a + 0.5);
}
long long int B_FuncCLNG(long double a)
{
    if(a >=  2147483647.5
    || a <  -2147483648.0) { B_ERROR(6); /* OVERFLOW */ }
    return (long long int)std::floor(a + 0.5);
}

long long int B_FuncINT(long double a)
{
    if(a > 32767 || a < -32768) { B_ERROR(6); /* OVERFLOW */ }
    return (long long int)(a);
}
