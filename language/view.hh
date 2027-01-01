//$TOKEN        VIEW
//$STATEMENT    <PRINT> N <TO> N
//$NAME         B_StmtVIEW_PRINT($1,$2)

#include "macro/screen.hh"

    void B_StmtVIEW_PRINT(int y1,int y2)
    B_TRACE_BEGIN
    {
        if(y2 < y1 || y1 < 1 || y2 > CurScreen->TextDimensions.second) B_ERROR(5);
        CurScreen->key_row_reserved=false;
        CurScreen->view_print = {y1,y2};
        CurScreen->SetCursorPos({1, y1});
    }
    B_TRACE_END(y1,y2)

//$TOKEN        VIEW
//$STATEMENT    <PRINT>
//$NAME         B_StmtVIEW_PRINT()

#include "macro/screen.hh"

    void B_StmtVIEW_PRINT()
    {
        CurScreen->key_row_reserved=B_RedrawKeys!=nullptr;
        CurScreen->view_print = {1, CurScreen->TextDimensions.second-CurScreen->key_row_reserved};
        CurScreen->SetCursorPos({1, 1});
    }

//$TOKEN        VIEW
//$STATEMENT    <SCREEN> (N,N)-(N,N)?,o?,o
//$NAME         B_StmtVIEW(true, $*)

#include "macro/screen_view.hh"


//$TOKEN        VIEW
//$STATEMENT    (N,N)-(N,N)?,o?,o
//$NAME         B_StmtVIEW(false, $*)

#include "macro/screen_view.hh"

//$TOKEN        VIEW
//$STATEMENT    
//$NAME         B_StmtVIEW()
#include "macro/screen_view_and_window.hh"

    // VIEW without parameters: reset view to the entire screen
    void B_StmtVIEW()
    {
        CurScreen->gfx_view   = { {0,0}, {CurScreen->GraphicsDimensions.first-1,
                                          CurScreen->GraphicsDimensions.second-1} };
        CurScreen->UpdateViewAndWindow();
    }
