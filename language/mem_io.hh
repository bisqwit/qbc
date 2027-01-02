//$TOKEN        DEF SEG
//$STATEMENT    =N
//$NAME         B_DefSeg = BAS_ULONG($1)

#include "macro/defseg.hh"

//$TOKEN        DEF SEG
//$STATEMENT    
//$NAME         B_DefSeg = ~BAS_ULONG(0)

#include "macro/defseg.hh"

//$TOKEN        PEEK
//$NUM_FUNCTION (N)

#include "macro/defseg.hh"
#include "macro/screen_graphics.hh"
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

            if(LegacyAddr == 0x417) return B_KeyboardFlags;
            // TODO: 0040:006C for timer
        }

        std::size_t real_address = B_DefSeg;
        real_address <<= 32;
        real_address += addr;
        return *reinterpret_cast<const unsigned char*>(real_address);
    }

//$TOKEN        POKE
//$STATEMENT    N,N

#include "macro/defseg.hh"
#include "macro/screen_graphics.hh"
#include "macro/tweakmode.hh"

    void B_StmtPOKE(BAS_ULONG addr, int value)
    {
        BAS_LNG temp = B_DefSeg;
        if(temp >= -0x8000 && temp < 0x10000)
        {
            BAS_ULONG LegacyAddr = addr + BAS_UINT(B_DefSeg) * 16;
            if(LegacyAddr == 0x417) { B_KeyboardFlags = value; return; }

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
                    CurScreen->SetPixel(x, y, value & 255);
                }
                else
                {
                    // Assume unchained mode!
                    int offs = LegacyAddr - 0xA0000;
                    int x = (offs % 80)*4, y = offs / 80;
                    if(outp::tweak_planes & 1) CurScreen->SetPixel(x+0, y, value & 255);
                    if(outp::tweak_planes & 2) CurScreen->SetPixel(x+1, y, value & 255);
                    if(outp::tweak_planes & 4) CurScreen->SetPixel(x+2, y, value & 255);
                    if(outp::tweak_planes & 8) CurScreen->SetPixel(x+3, y, value & 255);
                }
                return;
            }
        }

        std::size_t real_address = B_DefSeg;
        real_address <<= 32;
        real_address += addr;
        *reinterpret_cast<unsigned char*>(real_address) = value;
    }

//$TOKEN        VARPTR
//$NUM_FUNCTION (V)

    template<typename T>
    static inline BAS_ULONG B_FuncVARPTR(const T& t)
        { return reinterpret_cast<std::size_t>(&t) & 0xFFFFFFFFul; }

//$TOKEN        VARPTR$
//$STR_FUNCTION (V)

#include "macro/varptr_tags.hh"

    // VARPTR$ carries a native address for DRAW/PLAY, unlike numeric VARPTR.
    std::string B_EncodeVarptr(int typetag, std::uintptr_t offs, std::size_t width = 0)
    {
        B_VarptrTypes[offs] = {static_cast<unsigned char>(typetag), width};
        std::string result(VARPTR_LENGTH, (char)typetag);
        for(unsigned n=0; n<sizeof(offs); ++n)
        {
            result[n+1] = (char)( (offs >> (n*8)) & 0xFF );
        }
        return result;
    }
    #define t(t,v,type) std::string B_FuncVARPTR_S(const type& s) { return B_EncodeVarptr(t, reinterpret_cast<std::uintptr_t>(&s)); }
    VARPTR_TAG_List_Num(t)
    VARPTR_TAG_List_Str(t)
    #undef t

    template<typename String> requires std::is_convertible_v<const String&, std::string_view>
    std::string B_FuncVARPTR_S(const String& s)
    {
        return B_EncodeVarptr(VARPTR_TAG_STR, reinterpret_cast<std::uintptr_t>(s.data()), s.size());
    }

//$TOKEN        VARSEG
//$NUM_FUNCTION (V)

    template<typename T>
    static inline BAS_ULONG B_FuncVARSEG(const T& t)
        { return (reinterpret_cast<std::size_t>(&t) >> 16) >> 16; }
    // ^ Downshift twice by 16 is done to avoid compiler warning
    //   on platforms where size_t is 32 bits.
