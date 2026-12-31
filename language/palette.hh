//$TOKEN        PALETTE
//$STATEMENT    N,N
#include "macro/qb_palette.hh"

//$TOKEN        PALETTE
//$STATEMENT    <USING> A
//$NAME         B_StmtPALETTE_USING($1)

#include "macro/qb_palette.hh"
#include <type_traits>

    template<class T>
    void B_ApplyPalette(const T* values, std::size_t count)
    {
        if constexpr(!std::is_integral_v<T>) B_ERROR(13);
        else
        {
            auto n = CurScreen->Palette.size();
            if(!n || count<n) B_ERROR(5);
            for(std::size_t i=0; i<n; ++i) B_StmtPALETTE(i, values[i]);
        }
    }

    template<class T, std::size_t N>
    void B_StmtPALETTE_USING(const T (&values)[N]) { B_ApplyPalette(values,N); }

    template<class T>
    auto B_StmtPALETTE_USING(const T& a) -> decltype(a.container.size(),void())
    {
        B_ApplyPalette(a.container.data(),a.container.size());
    }

    template<class T>
    auto B_StmtPALETTE_USING(const T& a) -> decltype(a.Storage(),void())
    {
        auto [values,count] = a.Storage();
        B_ApplyPalette(values,count);
    }

//$TOKEN        PALETTE
//$STATEMENT
#include "macro/qb_palette.hh"
