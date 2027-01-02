//$TOKEN        INP
//$NUM_FUNCTION (N)

#include "macro/inp.hh"

//$TOKEN        OUT
//$STATEMENT    N,N

#include "macro/adlib_emu.hh"
#include "macro/screen.hh"
#include "macro/ioperm.hh"
#include "macro/tweakmode.hh"
#include <print>
#include "macro/sdlvideo.hh"

    // OUT programs a visible VGA mode, not a QB64 offscreen image.
    static void B_TweakVGA(int width, int height)
    {
        if(width < 8 || height < 8) B_ERROR(5);
        auto next = std::make_shared<Screen>();
        next->ReconfigureGraphics(width,height,8,8,0,ColorMode::S13);
        next->SetForegroundColor(15);
        next->dirty = true;
        B_Video.open(width,height);
        CurScreen = std::move(next);
        B_Video.manual=false;
        B_VideoPump = [](bool force){ B_Video.pump(force); };
        B_Video.pump(true, true);
    }

    void B_StmtOUT(int port, int value)
    B_TRACE_BEGIN
    {
        using namespace outp;
        switch(port)
        {
            case 0x3C8:
                palette_color_index=value & 255;
                subindex=0;
                palette_value=0;
                return;
            case 0x3C9:
                palette_value = (palette_value << 8) | ((value & 63) * 255 / 63);
                if(++subindex >= 3)
                {
                    subindex=0;
                    CurScreen->SetPalette(palette_color_index, palette_value);
                    palette_color_index = (palette_color_index + 1) & 255;
                    palette_value=0;
                }
                return;

            case 0x3C2: case 0x3C3:
                // Possible tweak-mode hacks!
                // Permit them.
                return;
            case 0x3D4: index_3D4=value; return;
            case 0x3D5: std::println(stderr, "3D5 write {:02X}, {:02X}", index_3D4, unsigned(value));
                        if(index_3D4 == 0x13)
                        {
                            std::println(stderr, "Changing to {}x{} mode", value*8, tweak_height); fflush(stderr);
                            B_TweakVGA(tweak_width=(value&255)*8, tweak_height);
                            return;
                        }
                        if(index_3D4 == 0x12)
                        {
                            std::println(stderr, "Changing to {}x{} mode", tweak_width, ((value+256)+1)/2); fflush(stderr);
                            B_TweakVGA(tweak_width, tweak_height=((value&255)+257)/2);
                            return;
                        }
                        return;
            case 0x3C4: index_3C4=value; return;
            case 0x3C5: if(index_3C4==2) tweak_planes=value; return;

            case 0x388: case 0x389: case 0x38A: case 0x38B: // AdLib
                AdlibEmulator.Output(port&3, value);
                return;

            /* TODO: Add support for PIT to change the default 18.2 clockrate */
        }
        GetIOperm(port);
        outportb(port, value);
    }
    B_TRACE_END(port,value)

//$TOKEN        WAIT
//$STATEMENT    N,N?,N

#include "macro/inp.hh"

#include <sched.h> // for sched_yield()

    void B_StmtWAIT(int port, int andvalue, int xorvalue=0)
    {
        for(;;)
        {
            int value = (B_FuncINP(port) ^ xorvalue) & andvalue;
            if(value != 0) break;
            sched_yield();
        }
    }
