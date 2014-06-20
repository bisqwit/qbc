//$TOKEN        CSRLIN
//$NUM_FUNCTION 

#include "macro/screen_base.hh"

    int B_FuncCSRLIN()
    {
        std::pair<int,int> pos = CurScreen->GetCursorPos();
        return pos.second;
    }
