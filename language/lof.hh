//$TOKEN        LOF
//$NUM_FUNCTION (F)

#include <sys/stat.h>
#include <unistd.h>
#include "macro/filedescriptor.hh"

    std::size_t B_FuncLOF(BAS_INT filenumber)
    B_TRACE_BEGIN
    {
        auto i = fdmap.find(filenumber);
        if(i == fdmap.end()) B_ERROR(52); // bad file number
        if(i->second->writable && std::fflush(i->second->stream.get())) B_ERROR_Errno();
        struct stat tmp;
        if(fstat(i->second->fd, &tmp) < 0) B_ERROR_Errno();
        return tmp.st_size;
    }
    B_TRACE_END(filenumber)
