//$TOKEN        ABS
//$NUM_FUNCTION (N)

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
