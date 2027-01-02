#include "macro/screen.hh"

    inline void B_StmtPALETTE(int index, int value)
    B_TRACE_BEGIN
    {
        auto& screen = *CurScreen;
        if(value == -1) return;
        if(screen.Palette.empty() || unsigned(index)>=screen.Palette.size()) B_ERROR(5);
        // SetPalette takes packed RGB, including when called by VGA OUT.
        // BASIC's PALETTE operand depends on the active screen mode.
        if(screen.colormode==ColorMode::EGA && screen.GraphicsDimensions.second==350)
        {
            if(unsigned(value)>63) B_ERROR(5);
            // SCREEN 9 EGA register bits are rgbRGB, high intensity in RGB.
            auto channel = [value](int shift) {
                return ((value>>shift)&1)*170 + ((value>>(shift+3))&1)*85;
            };
            value = (channel(2)<<16) | (channel(1)<<8) | channel(0);
        }
        else if(screen.colormode==ColorMode::S13 ||
                (screen.colormode==ColorMode::EGA && screen.GraphicsDimensions.second==480))
        {
            auto channel = [value](int shift) { return ((value>>shift)&63)*255/63; };
            value = (channel(0)<<16) | (channel(8)<<8) | channel(16);
        }
        screen.SetPalette(index,value);
    }
    B_TRACE_END(index,value)

    inline void B_StmtPALETTE()
    {
        CurScreen->Palette = CurScreen->DefaultPalette;
        CurScreen->dirty = true;
    }
