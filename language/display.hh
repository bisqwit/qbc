//$TOKEN        _DISPLAY
//$STATEMENT    

#include "macro/sdlvideo.hh"

    void B_Stmt_DISPLAY()
    {
        if(!B_Video.window) return;
        B_Video.pump(true, true);
        B_Video.manual=true;
    }
