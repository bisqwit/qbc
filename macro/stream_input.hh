#include "macro/filedescriptor.hh"

    QbFIstream& GET_STREAM_INPUT(int filenumber)
    B_TRACE_BEGIN
    {
        auto& f = B_File(filenumber);
        f.Prepare(false);
        return f.fpin;
    }
    B_TRACE_END(filenumber)
