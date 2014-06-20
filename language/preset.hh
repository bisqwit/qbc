//$TOKEN        PRESET
//$STATEMENT    [<STEP>] (N,N),N

#include "macro/screen_base.hh"

    void B_StmtPRESET(bool step, double x,double y, int color)
    {
        std::pair<int,int> coord = CurScreen->TranslateCoord(step,x,y);
        CurScreen->SetPixel(coord.first,coord.second, color);
    }


//$TOKEN        PRESET
//$STATEMENT    [<STEP>] (N,N)

#include "macro/screen_base.hh"

    void B_StmtPRESET(bool step, double x,double y)
    {
        std::pair<int,int> coord = CurScreen->TranslateCoord(step,x,y);
        CurScreen->SetPixel(coord.first,coord.second, CurScreen->GetBGC());
    }
