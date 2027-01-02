//$TOKEN        CLOSE
//$STATEMENT    ?%F

#include <unistd.h>
#include "macro/filedescriptor.hh"

    inline void B_StmtCLOSE()
    {
        if(int error = B_CloseAll()) B_ERROR(error);
    }
    template<typename ...T>
    inline void B_StmtCLOSE(BAS_INT filenumber, T&&... rest)
    B_TRACE_BEGIN
    {
        auto i = fdmap.find(filenumber); if(i == fdmap.end()) B_ERROR(52); // bad file number
        auto fp = i->second->stream.release();
        fdmap.erase(i);

        if(std::fclose(fp)) B_ERROR_Errno();
        if constexpr(sizeof...(T) != 0) B_StmtCLOSE(std::forward<T>(rest)...);
    }
    B_TRACE_END(filenumber)
