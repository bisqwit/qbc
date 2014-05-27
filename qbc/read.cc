#include <cstdlib> // strtol, strtold

#include "read.hh"
#include "types.hh"
#include "error.hh"
#include "likely.hh"

template<typename CharP>
static void SkipSpace(CharP& input)
{
    for(;;)
        switch(*input)
        {
            case ' ':  case '\t':
            case '\v':
            case '\r': case '\n':
                ++input;
                break;
            default:
                return;
        }
}

template<typename T, bool TrapErrors>
void B_ReadGeneric(T& target, const char* input)
{
    constexpr bool FloatType    = B_IsFloatType<T>::value;
    //constexpr bool UnsignedType = B_IsUnsignedType<T>::value;
    constexpr auto minvalue = B_MinValue<T>::value;
    constexpr auto maxvalue = B_MaxValue<T>::value;

    long double         longdouble_result;
    unsigned long long  longlong_result;
    bool negative           = false;
    bool definitely_integer = false;
    unsigned integer_base   = 10;

    SkipSpace(input);

    if(*input == '-') { negative = true; ++input; }
    if(*input == '+') ++input;

    if(*input == '&' && (input[1] == 'H' || input[1] == 'h'))
        { integer_base = 16; definitely_integer = true; input += 2; }
    else if(*input == '&' && (input[1] == 'O' || input[1] == 'o'))
        { integer_base =  8; definitely_integer = true; input += 2; }
    else if(*input == '&' && (input[1] == 'B' || input[1] == 'b'))
        { integer_base =  2; definitely_integer = true; input += 2; }
    else if(*input == '0' && (input[1] == 'X' || input[1] == 'x'))
        { integer_base = 16; definitely_integer = true; input += 2; }
    else if(*input == '0' && (input[1] == 'B' || input[1] == 'b'))
        { integer_base =  2; definitely_integer = true; input += 2; }

    if(unlikely(!*input)) { err: if(TrapErrors) B_ERROR(2); return; } // SYNTAX ERROR

    char*end = 0;
    longlong_result = std::strtol(input, &end, integer_base);

    if(!definitely_integer && (*end == '.' || *end == 'e' || *end == 'E'))
    {
        longdouble_result = std::strtold(input, &end);
        definitely_integer = false;
        if(*end == '!' || *end == '#') ++end;
    }
    else
    {
        longdouble_result = 0.l;
        switch(*end)
        {
            case '%':
            case '&':
                ++end;
                definitely_integer = true;
                break;
            case '!':
            case '#':
                if(definitely_integer) break;
                ++end;
                longdouble_result =  longlong_result;
                definitely_integer = false;
                break;
            default:
                definitely_integer = true;
        }
    }

    SkipSpace(end);
    if(*end && TrapErrors) goto err;

    switch(negative*2 + definitely_integer)
    {
        case 0: // not negative, not integer
            target = longdouble_result;
            if(TrapErrors && unlikely(!FloatType && longdouble_result > maxvalue)) B_ERROR(6); // overflow
            break;
        case 1: // not negative, integer
            target = longlong_result;
            if(TrapErrors && unlikely(!FloatType && longlong_result > maxvalue)) B_ERROR(6); // overflow
            break;
        case 2: // negative, not integer
            target = -longdouble_result;
            if(TrapErrors && unlikely(!FloatType && longdouble_result > -minvalue)) B_ERROR(6); // overflow
            break;
        case 3: // negative, integer
            target = -(long long)longlong_result;
            if(TrapErrors && unlikely(!FloatType && longlong_result > -minvalue)) B_ERROR(6); // overflow
            break;
    }
}


std::size_t DATA_PTR = 0;

template<typename T>
struct B_DoRead
{
    B_DoRead(T& target, const char* input)
    {
        B_ReadGeneric<T, false>(target, input);
    }
};
template<>
struct B_DoRead<std::string>
{
    B_DoRead(std::string& target, const char* input)
    {
        target = input;
    }
};


template<typename T>
void B_READ(T& target, const char* const* table, std::size_t table_size)
{
    if(unlikely(DATA_PTR >= table_size)) { B_ERROR(4); } /*OUT OF DATA*/
    B_DoRead<T>(target, table[DATA_PTR++]);
}

void B_RESTORE(std::size_t n)
{
    DATA_PTR = n;
}


template void B_READ<BAS_SGN>   (BAS_SGN&,   const char*const*, std::size_t);
template void B_READ<BAS_DBL>   (BAS_DBL&,   const char*const*, std::size_t);
template void B_READ<BAS_BYTE>  (BAS_BYTE&,  const char*const*, std::size_t);
template void B_READ<BAS_UBYTE> (BAS_UBYTE&, const char*const*, std::size_t);
template void B_READ<BAS_INT>   (BAS_INT&,   const char*const*, std::size_t);
template void B_READ<BAS_UINT>  (BAS_UINT&,  const char*const*, std::size_t);
template void B_READ<BAS_LNG>   (BAS_LNG&,   const char*const*, std::size_t);
template void B_READ<BAS_ULONG> (BAS_ULONG&, const char*const*, std::size_t);
template void B_READ<std::string>   (std::string&,   const char*const*, std::size_t);

template void B_ReadGeneric<long double,false> (long double& target, const char* input); // used by VAL
