//$TOKEN        SCREEN
//$NUM_FUNCTION (N,N?,N)

#include "macro/screen.hh"

    int B_FuncSCREEN(int y,int x, int colorflag=0)
    {
        std::pair<int,int> chr = CurScreen->ReadScreen(x,y);
        if(colorflag)
            return chr.second;
        return chr.first;
    }

//$TOKEN        SCREEN
//$STATEMENT    n?,n?,n?,n

#include "macro/sdlvideo.hh"

    void B_StmtSCREEN(int mode,int color=-1,int apage=-1,int vpage=-1)
    {
        (void)color;
        if(apage>0 || vpage>0) B_ERROR(5); // prototype: single page only
        if(mode==0 && !B_VideoPump) return;
        auto next=std::make_shared<Screen>();
        switch(mode)
        {
            case 0:  next->ReconfigureGraphics(640,400,8,16,0,ColorMode::EGA);
                     next->graphicsmode=false; break;
            case  1: next->ReconfigureGraphics(320,200,8,8,0,ColorMode::CGA); break;
            case  2: next->ReconfigureGraphics(640,200,8,8,0,ColorMode::mono); break;
            case  3: next->ReconfigureGraphics(720,348,9,14,0,ColorMode::mono); break;
            case  4: next->ReconfigureGraphics(640,400,8,16,0,ColorMode::mono); break;
            case  7: next->ReconfigureGraphics(320,200,8,8,0,ColorMode::EGA); break;
            case  8: next->ReconfigureGraphics(640,200,8,8,0,ColorMode::EGA); break;
            case  9: next->ReconfigureGraphics(640,350,8,14,0,ColorMode::EGA); break;
            case 10: next->ReconfigureGraphics(640,350,8,14,0,ColorMode::S10); break;
            case 11: next->ReconfigureGraphics(640,480,8,16,0,ColorMode::mono); break;
            case 12: next->ReconfigureGraphics(640,480,8,16,0,ColorMode::EGA); break;
            case 13: next->ReconfigureGraphics(320,200,8,8,0,ColorMode::S13); break;
            default: B_ERROR(5); // Illegal function call
        }
        if(mode && next->Palette.size() >= 16) next->SetForegroundColor(15);
        next->dirty=true;
        B_Video.open(next->GraphicsDimensions.first,next->GraphicsDimensions.second);
        CurScreen=std::move(next);
        B_VideoPump=[](bool force){ B_Video.pump(force); };
        B_ServiceUI(true);
    }
