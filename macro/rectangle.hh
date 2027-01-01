#include "macro/screen_line.hh"

    void B_Rectangle(bool fill, bool step1, double x1,double y1,
                     bool step2, double x2,double y2, std::optional<int> color={}, int style=-1)
    B_TRACE_BEGIN
    {
        auto a = CurScreen->TranslateCoord(step1,x1,y1);
        auto b = CurScreen->TranslateCoord(step2,x2,y2);
        const int attr = CurScreen->ColorOr(color, CurScreen->GetForegroundColor());
        if(fill)
        {
            auto view = CurScreen->GetGFXview();
            const int left = std::max(view.first.first, std::min(a.first,b.first));
            const int right = std::min(view.second.first, std::max(a.first,b.first));
            const int top = std::max(view.first.second, std::min(a.second,b.second));
            const int bottom = std::min(view.second.second, std::max(a.second,b.second));
            if(left <= right)
                for(int y=top; y<=bottom; ++y) CurScreen->Hline(y,left,right,attr);
            return;
        }
        B_DrawLine(a.first,a.second, b.first,a.second, attr,style);
        B_DrawLine(a.first,b.second, b.first,b.second, attr,style);
        B_DrawLine(a.first,a.second, a.first,b.second, attr,style);
        B_DrawLine(b.first,a.second, b.first,b.second, attr,style);
    }
    B_TRACE_END(fill,step1,x1,y1,step2,x2,y2,color,style)
