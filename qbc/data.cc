#include <cctype>

#include "data.hh"
#include "types.hh"
#include "error.hh"
#include "likely.hh"

template<typename T> struct B_IsBAS_STR : public std::false_type
{
    static inline void Assign(T&,const char*) { }
};
template<> struct B_IsBAS_STR<BAS_STR>: public std::true_type
{
    static inline void Assign(BAS_STR& res,const char*input) { res=input; }
};


template<typename T, bool FloatType, bool UnsignedType, unsigned long long minvalue, unsigned long long maxvalue>
void B_ReadGeneric(T& target, const char* input)
{
    long double         longdouble_result;
    unsigned long long  longlong_result;
    bool negative           = false;
    bool definitely_integer = false;
    unsigned integer_base   = 10;

    if(B_IsBAS_STR<T>::value) { B_IsBAS_STR<T>::Assign(target,input); return; }

    while(std::isspace(*input)) ++input;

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

    if(unlikely(!*input)) { err: B_ERROR(2); } // SYNTAX ERROR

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

    while(std::isspace(*end)) ++end;
    if(*end) goto err;

    switch(negative*2 + definitely_integer)
    {
        case 0: // not negative, not integer
            target = longdouble_result;
            if(unlikely(!FloatType && longdouble_result > maxvalue)) B_ERROR(6); // overflow
            break;
        case 1: // not negative, integer
            target = longlong_result;
            if(unlikely(!FloatType && longlong_result > maxvalue)) B_ERROR(6); // overflow
            break;
        case 2: // negative, not integer
            target = -longdouble_result;
            if(unlikely(!FloatType && longdouble_result > -minvalue)) B_ERROR(6); // overflow
            break;
        case 3: // negative, integer
            target = -(long long)longlong_result;
            if(unlikely(!FloatType && longlong_result > -minvalue)) B_ERROR(6); // overflow
            break;
    }
}


std::size_t DATA_PTR = 0;


template<typename T>
void B_READ(T& target, const char* const* table, std::size_t table_size)
{
    if(unlikely(DATA_PTR >= table_size)) { B_ERROR(4); } /*OUT OF DATA*/
    B_ReadGeneric<T, B_IsFloatType<T>::value,
                     B_IsUnsignedType<T>::value,
                     B_MinValue<T>::value,
                     B_MaxValue<T>::value>( target, table[DATA_PTR++] );
}

void B_RESTORE(std::size_t n)
{
    DATA_PTR = n;
}



#define InstantiateReadsFor(T) template void B_READ<T> (T&, const char*const*, std::size_t)

InstantiateReadsFor(BAS_SGN);
InstantiateReadsFor(BAS_DBL);
InstantiateReadsFor(BAS_BYTE);
InstantiateReadsFor(BAS_UBYTE);
InstantiateReadsFor(BAS_INT);
InstantiateReadsFor(BAS_UINT);
InstantiateReadsFor(BAS_LNG);
InstantiateReadsFor(BAS_ULONG);

template void B_ReadGeneric<long double,false,false,0l,0l>
    (long double& target, const char* input); // used by VAL
