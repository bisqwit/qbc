#include "macro/screen_graphics.hh"

    template<typename T1,typename T2>
    void B_StmtPSET(bool step, T1 x,T2 y, int color)
    {
        auto c = CurScreen->TranslateCoord(step,x,y);
        const auto& view = CurScreen->GetGFXview();
        if(c.first < view.first.first || c.first > view.second.first
        || c.second < view.first.second || c.second > view.second.second) return;
        CurScreen->SetPixel(c.first, c.second, color);
    }
