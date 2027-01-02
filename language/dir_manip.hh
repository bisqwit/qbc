//$TOKEN        CHDIR
//$STATEMENT    S

#include <unistd.h>
#include "macro/error_from_errno.hh"

    void B_StmtCHDIR(const char* s)
    B_TRACE_BEGIN
    {
        if(chdir(s) < 0)
            B_ERROR_Errno();
    }
    B_TRACE_END(s)

    void B_StmtCHDIR(const std::string& s) { B_StmtCHDIR(s.c_str()); }

//$TOKEN        MKDIR
//$STATEMENT    S

#include <sys/stat.h>
#include "macro/error_from_errno.hh"

    void B_StmtMKDIR(const char* s)
    B_TRACE_BEGIN
    {
        if(mkdir(s, 0755) < 0)
            B_ERROR_Errno();
    }
    B_TRACE_END(s)

    void B_StmtMKDIR(const std::string& s) { B_StmtMKDIR(s.c_str()); }

//$TOKEN        RMDIR
//$STATEMENT    S

#include <unistd.h>
#include "macro/error_from_errno.hh"

    void B_StmtRMDIR(const char* s)
    B_TRACE_BEGIN
    {
        if(rmdir(s) < 0)
            B_ERROR_Errno();
    }
    B_TRACE_END(s)

    void B_StmtRMDIR(const std::string& s) { B_StmtRMDIR(s.c_str()); }
