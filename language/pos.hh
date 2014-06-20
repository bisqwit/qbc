//$TOKEN        POS
//$NUM_FUNCTION (N)

#include "macro/screen_base.hh"

    int B_FuncPOS(int=0)
    {
        std::pair<int,int> pos = CurScreen->GetCursorPos();
        return pos.first;
    }
