//$TOKEN        SEEK
//$STATEMENT    F,N

#include "macro/filedescriptor.hh"

    void B_StmtSEEK(BAS_INT number, BAS_LNG position)
    {
        B_File(number).Seek(position);
    }
