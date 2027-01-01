#include "macro/screen.hh"

    void B_StmtCOLOR(std::optional<int> fg,std::optional<int> bg={})
    B_TRACE_BEGIN
    {
        if(CurScreen->colormode == ColorMode::mono)
        {
            // In screen 1, the following exceptions apply:
            // fg means background
            // bg means palette
            if(CurScreen->HasColor(fg)) CurScreen->SetBackgroundColor(*fg);
            if(bg && *bg >= 0) switch(*bg & 1)
            {
                case 0:
                    // set the following palettes:
                    //   1 = 2(green); 2 = 4(red); 3 = 6(yellow)
                    //FIXME
                    break;
                case 1:
                    // set the following palettes:
                    //   1 = 3(cyan); 2 = 5(magenta); 3=7(white)
                    //FIXME
                    break;
            }
            return;
        }
        if(CurScreen->HasColor(fg)) CurScreen->SetForegroundColor(*fg);
        if(CurScreen->HasColor(bg)) CurScreen->SetBackgroundColor(*bg);
    }
    B_TRACE_END(fg,bg)
