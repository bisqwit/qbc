//$TOKEN        PMAP
//$NUM_FUNCTION (N,N)

#include "macro/screen.hh"

    BAS_SNG B_FuncPMAP(BAS_SNG value, int axis)
    {
        const auto& s = *CurScreen;
        if(!s.graphicsmode || unsigned(axis)>3) B_ERROR_ARGS(5,value,axis);
        float mul = axis&1 ? s.gfx_coordinate_mul.second : s.gfx_coordinate_mul.first;
        float add = axis&1 ? s.gfx_coordinate_add.second : s.gfx_coordinate_add.first;
        if(!mul) B_ERROR_ARGS(5,value,axis);
        return axis<2 ? value*mul+add : (value-add)/mul;
    }
