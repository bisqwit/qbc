//$TOKEN        PAINT
//$STATEMENT    [<STEP>] (N,N),S?,n?,s
//$WARNING      PAINT with a string pattern is not implemented (runtime error 73)

#include "macro/paint.hh"

    void B_StmtPAINT(bool step, double x,double y, const std::string& paint,
                     int border=-1, const std::string& background = "")
    {
        B_ERROR(73); // Pattern fills are not implemented.
    }


//$TOKEN        PAINT
//$STATEMENT    [<STEP>] (N,N)?,n?,n

#include "macro/paint.hh"

    void B_StmtPAINT(bool step, double x,double y, int paint=-1,         int border=-1)
    {
        if(paint == -1) paint = CurScreen->GetForegroundColor();
        if(border == -1) border = paint;
        CurScreen->Paint(CurScreen->TranslateCoord(step,x,y), paint, border);
    }

