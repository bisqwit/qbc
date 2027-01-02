//$TOKEN        READ
//$STATEMENT    %V

#include "macro/data.hh"
#include "macro/readfrom.hh"

    static inline void B_StmtREAD() {}

    template<typename T, typename... Rest>
    void B_StmtREAD(T& target, Rest&&... rest)
    {
        if(B_DataPtr >= DATA_COUNT) B_ERROR(4);
        if constexpr(std::is_convertible_v<const T&, std::string_view>)
            target = DATA_TABLE[B_DataPtr++];
        else
            B_ReadGeneric<T,true>(target, DATA_TABLE[B_DataPtr++]);

        B_StmtREAD( std::forward<Rest>(rest)... );
    }
