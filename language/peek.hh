//$TOKEN        PEEK
//$NUM_FUNCTION (N)

#include "macro/defseg.hh"
#include "macro/screen_base.hh"
#include "macro/tweakmode.hh"

    int B_FuncPEEK(BAS_ULONG addr)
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

                //fprintf(stderr, "DoPEEK(%d,%d)\n",x,y);

                if(y < 25 && x < 80)
                {
                    std::pair<int,int> chr = CurScreen->ReadScreen(x+1, y+1);
                    if(colorflag) return chr.second;
                    return chr.first;
                }
            }
            // VGA MODE13 emulation
            if(LegacyAddr >= 0xA0000 && LegacyAddr <= 0xAFFFF)
            {
                int offs = LegacyAddr - 0xA0000;
                int x = offs % 320, y = offs / 320;
                return CurScreen->GetPixel(x,y);
            }
        }

        std::size_t real_address = B_DefSeg;
        real_address <<= 32;
        real_address += addr;
        return *reinterpret_cast<const unsigned char*>(real_address);
    }
