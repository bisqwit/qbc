#include "macro/screen_graphics.hh"

    template<typename T1,typename T2>
    void B_PlotPixel(bool preset,bool step, T1 x,T2 y,std::optional<int> color)
    {
        auto c = CurScreen->TranslateCoord(step,x,y);
        const auto& view = CurScreen->GetGFXview();
        if(c.first < view.first.first || c.first > view.second.first
        || c.second < view.first.second || c.second > view.second.second) return;
        CurScreen->SetPixel(c.first, c.second, color.value_or(preset ? CurScreen->GetBackgroundColor()
                                                                     : CurScreen->GetForegroundColor()));
    }

    template<typename T1,typename T2>
    void B_StmtPSET(bool step, T1 x, T2 y, std::optional<int> color={})
    B_TRACE_BEGIN
    {
        B_PlotPixel(false, step, x,y, color);
    }
    B_TRACE_END(step,x,y,color)

    template<typename T1,typename T2>
    void B_StmtPRESET(bool step, T1 x, T2 y, std::optional<int> color={})
    B_TRACE_BEGIN
    {
        B_PlotPixel(true, step, x,y, color);
    }
    B_TRACE_END(step,x,y,color)
