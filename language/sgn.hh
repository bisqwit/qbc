//$TOKEN        SGN
//$NUM_FUNCTION (N)

#include <type_traits>

    template<typename T>
    inline typename std::enable_if<!B_IsUnsignedType<T>::value,BAS_INT>::type
           B_FuncSGN(T n)
    {
        return n < 0 ? -1 : n > 0 ? 1 : 0;
    }
    template<typename T>
    inline typename std::enable_if<B_IsUnsignedType<T>::value,BAS_INT>::type
           B_FuncSGN(T n)
    {
        return n > 0;
    }
