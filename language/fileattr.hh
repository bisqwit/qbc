//$TOKEN        FILEATTR
//$NUM_FUNCTION (N,N)

#include "macro/filedescriptor.hh"

    int B_FuncFILEATTR(int filenumber, int attribute)
    {
        auto i = fdmap.find(filenumber);
        if(i == fdmap.end()) B_ERROR(52); // bad file number
        switch(attribute)
        {
            case 2: return i->fd; // file handle
            case 1: // file mode: 1=INPUT, 2=OUTPUT, 4=RANDOM, 8=APPEND, 32=BINARY
                unsigned result=0;
                switch(i->mode_bitmask >> 4)
                {
                    case 1: result = 4; break; // RANDOM
                    case 3: result = 32; break; // BINARY
                    case 4: result = 8; break; // RANDOM
                    default: result = (i->mode_bitmask & 2) ? 2 : 1; // INPUT and OUTPUT
                }
                return result;
        }
        B_ERROR(5); // illegal function call
    }
