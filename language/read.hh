//$TOKEN        READ
//$STATEMENT    %V

#include "macro/data.hh"
#include "macro/readfrom.hh"

    template<typename T>
    struct B_DoRead
    {
        B_DoRead(T& target, const char* input)
        {
            B_ReadGeneric<T, true>(target, input);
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

    static inline void B_StmtREAD() {}

    template<typename T, typename... Rest>
    void B_StmtREAD(T& target, Rest&&... rest)
    {
        if(unlikely( B_DataPtr >= DATA_COUNT)) { B_ERROR(4); } //OUT OF DATA
        B_DoRead<T>(target, DATA_TABLE[ B_DataPtr++ ]);

        B_StmtREAD( std::forward<Rest>(rest)... );
    }
