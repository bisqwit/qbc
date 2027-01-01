#include <cmath>
#include <algorithm>
#include <cstdint>
#include "macro/screen_graphics.hh"

    // Clip in parameter space. A parallel line is either inside this
    // slab or completely outside it, so no division is needed for it.
    bool ClipLine(int& x1,int& y1, int& x2,int& y2,
                  int vx1,int vy1, int vx2,int vy2)
    {
        double first = 0, last = 1;
        auto slab = [&](double a, double b, double lo, double hi)
        {
            if(a == b) return a >= lo && a <= hi;
            double enter = (lo-a)/(b-a), leave = (hi-a)/(b-a);
            if(enter > leave) std::swap(enter, leave);
            first = std::max(first, enter);
            last = std::min(last, leave);
            return first <= last;
        };
        if(!slab(x1,x2,vx1,vx2) || !slab(y1,y2,vy1,vy2)) return false;
        const double dx = double(x2)-x1, dy = double(y2)-y1;
        x2 = std::lround(x1 + last*dx);
        y2 = std::lround(y1 + last*dy);
        x1 = std::lround(x1 + first*dx);
        y1 = std::lround(y1 + first*dy);
        return true;
    }

    void B_DrawLine(int x1,int y1, int x2,int y2, int color, int style=-1)
    {
        auto& screen = *CurScreen;
        const auto& view = screen.GetGFXview();
        if(!ClipLine(x1,y1,x2,y2, view.first.first,view.first.second,
                     view.second.first,view.second.second)) return;

        std::uint16_t mask = style;
        if(mask == 0xffff && y1 == y2)
            return screen.Hline(y1, std::min(x1,x2), std::max(x1,x2), color);
        if(mask == 0xffff && x1 == x2)
            return screen.Vline(x1, std::min(y1,y2), std::max(y1,y2), color);

        const int dx = std::abs(x2-x1), dy = std::abs(y2-y1);
        const int sx = x1 < x2 ? 1 : -1, sy = y1 < y2 ? 1 : -1;
        int error = dx-dy;
        for(;;)
        {
            if(mask & 0x8000) screen.SetPixel(x1,y1,color);
            if(x1 == x2 && y1 == y2) break;
            mask = std::uint16_t((mask << 1) | (mask >> 15));
            int twice = 2*error;
            if(twice > -dy) { error -= dy; x1 += sx; }
            if(twice <  dx) { error += dx; y1 += sy; }
        }
    }

    void B_StmtLINE(bool step1, double x1,double y1, bool step2, double x2,double y2,
                    std::optional<int> color={}, int style=-1)
    B_TRACE_BEGIN
    {
        auto a = CurScreen->TranslateCoord(step1,x1,y1);
        auto b = CurScreen->TranslateCoord(step2,x2,y2);
        B_DrawLine(a.first,a.second, b.first,b.second,
                   CurScreen->ColorOr(color,CurScreen->GetForegroundColor()), style);
    }
    B_TRACE_END(step1,x1,y1,step2,x2,y2,color,style)
