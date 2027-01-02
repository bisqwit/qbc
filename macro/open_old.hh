#include "macro/open.hh"

    void B_OPEN_OLD(std::string_view filename, BAS_INT filenumber, std::string_view mode, BAS_LNG reclen=0)
    B_TRACE_BEGIN
    {
        if(mode.size() == 1)
            switch(std::toupper(static_cast<unsigned char>(mode[0])))
            {
                case 'I': B_OPEN(filename,filenumber, 0x01, reclen); return;
                case 'O': B_OPEN(filename,filenumber, 0x12, reclen); return;
                case 'R': B_OPEN(filename,filenumber, 0x23, reclen); return;
                case 'A': B_OPEN(filename,filenumber, 0x32, reclen); return;
                case 'B': B_OPEN(filename,filenumber, 0x53, reclen); return;
            }
        B_ERROR(54); // bad file mode
    }
    B_TRACE_END(filename,filenumber,mode,reclen)
