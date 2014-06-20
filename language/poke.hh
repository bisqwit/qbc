//$TOKEN        POKE
//$STATEMENT    N,N

#include "macro/defseg.hh"
#include "macro/screen_base.hh"
#include "macro/tweakmode.hh"

    void B_StmtPOKE(BAS_ULONG addr, int value)
    {
        BAS_LNG temp = B_DefSeg;
        if(temp >= -0x8000 && temp < 0x10000)
        {
            BAS_ULONG LegacyAddr = addr + BAS_UINT(B_DefSeg) * 16;

            // VGA TEXTMODE emulation
            if(LegacyAddr >= 0xB8000 && LegacyAddr <= 0xBAFFF)
            {
                // Do transparent text mode poke emulation
                int offs = LegacyAddr - 0xB8000;

                // Cannot use B_FuncWIDTH() here, because the terminal
                // width may be random but code usually assumes that
                // we have a width of 80, because that's how DOS works.

                int wid = 80;//B_FuncWIDTH();

                int y = offs / (wid*2);
                int x = (offs / 2) % wid;
                int colorflag = offs % 2;

                //fprintf(stderr, "DoPOKE(%d,%d)\n",x,y);

                if(y < 25 && x < 80)
                    CurScreen->ScreenPOKE(x+1, y+1, colorflag, value);
                return;
            }

            // VGA MODE 13 emulation
            if(LegacyAddr >= 0xA0000 && LegacyAddr <= 0xAFFFF)
            {
                if(outp::tweak_planes == ~0u)
                {
                    int offs = LegacyAddr - 0xA0000;
                    int x = offs % 320, y = offs / 320;
                    CurScreen->ScreenPOKE(x, y, false, value);
                }
                else
                {
                    // Assume unchained mode!
                    int offs = LegacyAddr - 0xA0000;
                    int x = (offs % 80)*4, y = offs / 80;
                    if(outp::tweak_planes & 1) CurScreen->ScreenPOKE(x+0, y, false, value);
                    if(outp::tweak_planes & 2) CurScreen->ScreenPOKE(x+1, y, false, value);
                    if(outp::tweak_planes & 4) CurScreen->ScreenPOKE(x+2, y, false, value);
                    if(outp::tweak_planes & 8) CurScreen->ScreenPOKE(x+3, y, false, value);
                }
                return;
            }
        }

        std::size_t real_address = B_DefSeg;
        real_address <<= 32;
        real_address += addr;
        *reinterpret_cast<unsigned char*>(real_address) = value;
    }
