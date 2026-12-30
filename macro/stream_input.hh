#include "macro/filedescriptor.hh"

    QbFIstream& GET_STREAM_INPUT(int filenumber)
    {
        auto& f = B_File(filenumber);
        f.Prepare(false);
        return f.fpin;
    }
