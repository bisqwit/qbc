#include "macro/screen.hh"

    void B_StmtWIDTH(int w,int h)
    B_TRACE_BEGIN
    {
        auto& screen = *CurScreen;
        if(screen.TextDimensions==std::make_pair(w,h)) return;
        // Resize the emulated text grid. Do not resize the host terminal.
        if(!screen.in_terminal) B_ERROR(73);
        if((w!=40 && w!=80) || (h!=25 && h!=43 && h!=50)) B_ERROR(5);
        screen.TextDimensions = {w,h};
        screen.view_print = {1,h};
        screen.pages[screen.active_page].TextBuffer.assign(w*h,Screen::TextSlot{screen.fgc,screen.bgc,' '});
        if(screen.terminal()) B_Write("\033[2J",4);
        screen.SetCursorPos({1,1});
        if(B_RedrawKeys) B_RedrawKeys();
    }
    B_TRACE_END(w,h)
    inline void B_StmtWIDTH_widthonly(int w) { B_StmtWIDTH(w,CurScreen->TextDimensions.second); }
    inline void B_StmtWIDTH_heightonly(int h) { B_StmtWIDTH(CurScreen->TextDimensions.first,h); }
