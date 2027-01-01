//$TOKEN        PAINT
//$STATEMENT    [<STEP>] (N,N),S?,o?,s
//$WARNING      PAINT with a string pattern is not implemented (runtime error 73)

#include "macro/paint.hh"

    void B_StmtPAINT(bool step, double x,double y, const std::string& paint,
                     std::optional<int> border={}, const std::string& background = "")
    {
        B_ERROR_ARGS(73,step,x,y,paint,border,background); // Pattern fills are not implemented.
    }


//$TOKEN        PAINT
//$STATEMENT    [<STEP>] (N,N)?,o?,o

#include "macro/paint.hh"

    void B_StmtPAINT(bool step, double x,double y, std::optional<int> paint={}, std::optional<int> border={})
    B_TRACE_BEGIN
    {
        int fill = CurScreen->ColorOr(paint, CurScreen->GetForegroundColor());
        int edge = CurScreen->ColorOr(border, fill);
        CurScreen->Paint(CurScreen->TranslateCoord(step,x,y), fill, edge);
    }
    B_TRACE_END(step,x,y,paint,border)
