//$TOKEN        CHDIR
//$STATEMENT    S

#include <unistd.h>
#include "macro/error_from_errno.hh"

    void B_StmtCHDIR(const std::string& s)
    B_TRACE_BEGIN
    {
        if(chdir(s.c_str()) < 0)
            B_ERROR_Errno();
    }
    B_TRACE_END(s)

//$TOKEN        MKDIR
//$STATEMENT    S

#include <sys/stat.h>
#include "macro/error_from_errno.hh"

    void B_StmtMKDIR(const std::string& s)
    B_TRACE_BEGIN
    {
        if(mkdir(s.c_str(), 0755) < 0)
            B_ERROR_Errno();
    }
    B_TRACE_END(s)

//$TOKEN        RMDIR
//$STATEMENT    S

#include <unistd.h>
#include "macro/error_from_errno.hh"

    void B_StmtRMDIR(const std::string& s)
    B_TRACE_BEGIN
    {
        if(rmdir(s.c_str()) < 0)
            B_ERROR_Errno();
    }
    B_TRACE_END(s)
