#include "macro/filedescriptor.hh"

    PrintStreamBase& GET_STREAM_OUTPUT(int filenumber)
    {
        auto& f = B_File(filenumber);
        f.Prepare(true);
        return f.fpout;
    }
