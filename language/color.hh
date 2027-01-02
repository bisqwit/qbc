//$TOKEN        COLOR
//$STATEMENT    o?,o?,N
#include "macro/screen_color.hh"
#include "macro/screen_bordercolor.hh"

    inline void B_StmtCOLOR(std::optional<int> fg,std::optional<int> bg,int border)
    B_TRACE_BEGIN
    {
        B_StmtCOLOR(fg,bg);
        if(CurScreen->HasColor(border)) CurScreen->SetBorderColor(border);
    }
    B_TRACE_END(fg,bg,border)

//$TOKEN        COLOR
//$STATEMENT    o?,o?
#include "macro/screen_color.hh"
