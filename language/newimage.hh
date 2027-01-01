//$TOKEN        _NEWIMAGE
//$NUM_FUNCTION (N,N?,N)
#include "macro/image_handles.hh"
#include <limits>
#include <tuple>

    int B_Func_NEWIMAGE(int width, int height, int bpp=-1)
    B_TRACE_BEGIN
    {
        if(width<1 || height<1) B_ERROR(5);
        auto p = std::make_shared<Screen>();
        bool text = bpp==0 || (bpp==-1 && !CurScreen->graphicsmode);
        int fw=8, fh=8;
        ColorMode mode=CurScreen->colormode;
        switch(bpp)
        {
            case -1:
                if(CurScreen->font)
                    std::tie(fw,fh) = CurScreen->FontDimensions;
                else fh=16;
                break;
            case 0: mode=ColorMode::EGA; fh=16; break;
            case 1: mode=ColorMode::CGA; break;
            case 2: case 3: case 4: case 11: mode=ColorMode::mono; break;
            case 7: case 8: case 9: case 12: mode=ColorMode::EGA; break;
            case 10: mode=ColorMode::S10; break;
            case 13: case 256: mode=ColorMode::S13; break;
            case 32: mode=ColorMode::RGB32; break;
            default: B_ERROR(5);
        }
        // Screen uses signed pixel offsets and dimensions.
        const int max = std::numeric_limits<int>::max();
        if(width > max / height / (text ? fw*fh : 1)
           || B_Images.size() >= std::size_t(max-1)) B_ERROR(7);
        try
        {
            p->ReconfigureGraphics(text ? width*fw : width, text ? height*fh : height,
                                   fw,fh,0,mode);
            p->graphicsmode = !text;
            if(bpp==-1 && CurScreen->font)
            {
                p->Palette=CurScreen->Palette;
                p->DefaultPalette=CurScreen->DefaultPalette;
                p->fgc=CurScreen->fgc;
                p->bgc=CurScreen->bgc;
            }
            else if(mode==ColorMode::RGB32) p->fgc=0xffffff;
            else if(p->Palette.size()>=16) p->fgc=15;
            B_Images.push_back(p);
        }
        catch(const std::bad_alloc&) { B_ERROR(7); }
        return -1-int(B_Images.size());
    }
    B_TRACE_END(width,height,bpp)
