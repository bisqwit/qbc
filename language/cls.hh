//$TOKEN        CLS
//$STATEMENT    n
#include "macro/screen.hh"

    void B_StmtCLS(int type) // clear_level (0/1/2/-1)
    B_TRACE_BEGIN
    {
        // CLS -1:
        //   IN TEXT MODES:     AS CLS 2
        //   IN GRAPHICS MODES: AS CLS 1
        // 
        // CLS  0:
        //   Clears the entire screen, and sets cursor in the top of VIEW PRINT.
        // 
        // CLS  1:
        //   IN TEXT MODES:
        //     Does nothing (does not even change the cursor)
        //   IN GRAPHICS MODES:
        //     Clears the VIEW region (*NOT* VIEW PRINT).
        //         Does NOT clear the VIEW PRINT region. Does not touch cursor location.
        // 
        // CLS  2:
        //   Clears the VIEW PRINT region, and sets cursor in the top of VIEW PRINT.
        //         
        std::pair<std::pair<int,int>, std::pair<int,int>> clear_graphics{ {0,0}, {0,0} };
        std::pair<int,int> clear_text {0,0};
        bool reset_cursor = true;

        switch(type==-1 ? (CurScreen->graphicsmode ? 1 : 2) : type)
        {
            case 0:
                clear_text = {1,CurScreen->TextDimensions.second+1};
                break;
            case 1:
                clear_graphics = CurScreen->gfx_view;
                clear_graphics.second.first  += 1;
                clear_graphics.second.second += 1;
                reset_cursor = false;
                break;
            case 2:
                clear_text = CurScreen->GetViewPrint();
                clear_text.second += 1;
                break;
            default:
                B_ERROR(5); // Illegal function call
        }

        for(int y=clear_text.first; y<clear_text.second; ++y) CurScreen->ClearTextLine(y);
        if(CurScreen->graphicsmode && clear_graphics.second.first > clear_graphics.first.first)
        {
            int c = CurScreen->GetBackgroundColor();
            for(int y=clear_graphics.first.second; y<clear_graphics.second.second; ++y)
            {
                auto& s = *CurScreen; /* FIXME: Why not use Hline here? */
                auto row = s.pages[s.active_page].GraphicsBuffer.begin() + (y+s.border)*s.stride;
                std::fill(row + s.border + clear_graphics.first.first,
                          row + s.border + clear_graphics.second.first, c);
            }
            CurScreen->dirty=true;
        }
        if(B_RedrawKeys) B_RedrawKeys();
        if(reset_cursor)
            CurScreen->SetCursorPos(std::pair<int,int> (1, CurScreen->GetViewPrint().first));
    }
    B_TRACE_END(type)
