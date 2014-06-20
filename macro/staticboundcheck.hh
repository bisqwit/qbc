//$TOKEN BASE
#include "macro/likely.hh"

    template<long begin, std::size_t size, typename T>
    static inline T B_StaticBoundCheck(T value)
    {
        if(unlikely(std::size_t(value-begin) >= size)) B_ERROR(9); // subscript out of range
        return value;
    }
