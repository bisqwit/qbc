#include "macro/filedescriptor.hh"

    PrintStreamBase& GET_STREAM_OUTPUT(int filenumber)
    B_TRACE_BEGIN
    {
        auto& f = B_File(filenumber);
        f.Prepare(true);
        return f.fpout;
    }
    B_TRACE_END(filenumber)
