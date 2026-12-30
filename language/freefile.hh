//$TOKEN        FREEFILE
//$NUM_FUNCTION 

#include "macro/filedescriptor.hh"

    BAS_INT B_FuncFREEFILE()
    {
        int number = 1;
        for(const auto& file: fdmap)
        {
            if(file.first != number) break;
            ++number;
        }
        if(number > 255) B_ERROR(67);
        return number;
    }
