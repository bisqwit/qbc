//$TOKEN RANDOM

#include "macro/open.hh"

    template<typename T>
    void B_OPEN(const T& filename,BAS_INT filenumber, const std::string& mode, unsigned bitmask, BAS_LNG reclen=0)
    {
        if(mode.size() == 1)
            switch(mode[0])
            {
                case 'O': B_OPEN(filename,filenumber, (2 << 4) + (bitmask|2), reclen); return;
                case 'I': B_OPEN(filename,filenumber, (2 << 4) + (bitmask|1), reclen); return;
                case 'R': B_OPEN(filename,filenumber, (1 << 4) + (bitmask|3), reclen); return;
                case 'B': B_OPEN(filename,filenumber, (3 << 4) + (bitmask|3), reclen); return;
                case 'A': B_OPEN(filename,filenumber, (4 << 4) + (bitmask|2), reclen); return;
            }
        B_ERROR(54); // bad file mode
    }
