//$TOKEN        POINT
//$NUM_FUNCTION (N,N)

#include "macro/screen_graphics.hh"

    int B_FuncPOINT(double x,double y)
    B_TRACE_BEGIN
    {
        auto saved=CurScreen->last_coord;
        auto coord=CurScreen->TranslateCoord(false,x,y);
        CurScreen->last_coord=saved;
        return CurScreen->GetPixel(coord.first,coord.second);
    }
    B_TRACE_END(x,y)

//$TOKEN        POINT
//$NUM_FUNCTION (N)

#include "macro/screen.hh"

    BAS_SNG B_FuncPOINT(int axis)
    {
        const auto& s = *CurScreen;
        if(!s.graphicsmode || unsigned(axis)>3) B_ERROR_ARGS(5,axis);
        const bool y = axis&1;
        float p = y ? s.last_coord.second : s.last_coord.first;
        if(axis>=2 && s.gfx_window_set) return p;
        return y ? p*s.gfx_coordinate_mul.second + s.gfx_coordinate_add.second
                 : p*s.gfx_coordinate_mul.first + s.gfx_coordinate_add.first;
    }
