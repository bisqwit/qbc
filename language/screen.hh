//$TOKEN        SCREEN
//$NUM_FUNCTION (N,N?,N)

#include "macro/screen.hh"

    int B_FuncSCREEN(int y,int x, int colorflag=0)
    B_TRACE_BEGIN
    {
        std::pair<int,int> chr = CurScreen->ReadScreen(x,y);
        if(colorflag)
            return chr.second;
        return chr.first;
    }
    B_TRACE_END(y,x,colorflag)

//$TOKEN        SCREEN
//$STATEMENT    n?,n?,n?,n

#include "macro/sdlvideo.hh"
#include "macro/image_handles.hh"

    void B_StmtSCREEN(int mode,int color=-1,int apage=-1,int vpage=-1)
    B_TRACE_BEGIN
    {
        (void)color;
        if(apage>0 || vpage>0) B_ERROR(5); // prototype: single page only
        if(mode==0 && !B_VideoPump) return;
        std::shared_ptr<Screen> next;
        if(mode < -1)
        {
            auto index = unsigned(-(mode+2));
            if(index>=B_Images.size()) B_ERROR(5);
            next=B_Images[index];
        }
        else next=std::make_shared<Screen>();
        if(mode >= -1) switch(mode)
        {
             /* Note: Support for all these screen modes:
             SCREEN GWIDTH TWIDTH   ATTRIBUTES  PALETTE   PAGES
             0              40x25   16,16,16    64        8
             0              40x43   16,16,16    64        8
             0              40x50   16,16,16    64        8
             0              80x25   16,16,16    64        8
             0              80x43   16,16,16    64        8
             0              80x50   16,16,16    64        8

             1      320x200 40x25   4,4         16        1
             2      640x200 80x25   2,2         16        1
             3      720x348 80x25   1,1         -         2
             4      640x400 80x25   16,1        -         1
             7      320x200 40x25   16,16       16        8
             8      640x200 80x25   16,16       16        4

             9      640x350 80x25   16,16       64        2 Color mapping: 0123 -> 0145
             9      640x350 80x43   16,16       64        2

             10     640x350 80x25   4,4         9         2 Color mapping: 0123 -> 0145
             10     640x350 80x43   4,4         9         2

             11     640x480 80x30   2,2         262144    1 // pal: 0,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,0
             11     640x480 80x60   2,2         262144    1

             12     640x480 80x30   16,16       262144    1 // pal: 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16
             12     640x480 80x60   16,16       262144    1

             13     320x200 40x25   256,256     262144    1 // pal: 256 colors
            */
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
        if(mode>0 && next->Palette.size() >= 16) next->SetForegroundColor(15);
        next->dirty=true;
        B_Video.open(next->GraphicsDimensions.first,next->GraphicsDimensions.second);
        CurScreen=std::move(next);
        B_Video.manual=false;
        B_VideoPump=[](bool force){ B_Video.pump(force); };
        if(B_RedrawKeys) B_RedrawKeys();
        B_Video.pump(true, true);
    }
    B_TRACE_END(mode,color,apage,vpage)
