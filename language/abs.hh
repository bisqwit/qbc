//$TOKEN        ABS
//$NUM_FUNCTION (N)

#include <type_traits>
#include <cmath>

    template<typename T>
    inline typename std::enable_if<B_IsFloatType<T>::value,T>::type
           B_FuncABS(T n)
    {
        return std::fabs(n);
    }
    template<typename T>
    inline typename std::enable_if<std::is_integral<T>::value
                               && !B_IsUnsignedType<T>::value, T>::type
           B_FuncABS(T n)
    {
        return std::labs(n);
    }
    template<typename T>
    inline typename std::enable_if<B_IsUnsignedType<T>::value, T>::type
           B_FuncABS(T n)
    {
        return n;
    }
    /*
    inline BAS_UBYTE B_FuncABS(BAS_BYTE n) { return std::labs(n); }
    inline BAS_UINT  B_FuncABS(BAS_INT  n) { return std::labs(n); }
    inline BAS_ULONG B_FuncABS(BAS_LNG  n) { return std::labs(n); }
    inline BAS_UOFFS B_FuncABS(BAS_OFFS n) { return std::labs(n); }
    inline BAS_UBYTE B_FuncABS(BAS_UBYTE n) { return n; }
    inline BAS_UINT  B_FuncABS(BAS_UINT n)  { return n; }
    inline BAS_ULONG B_FuncABS(BAS_ULONG n) { return n; }
    inline BAS_UOFFS B_FuncABS(BAS_UOFFS n) { return n; }
    inline BAS_SNG   B_FuncABS(BAS_SNG n) { return std::fabs(n); }
    inline BAS_DBL   B_FuncABS(BAS_DBL n) { return std::fabs(n); }
    inline BAS_FLT   B_FuncABS(BAS_FLT n) { return std::fabs(n); }
    */
