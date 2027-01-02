#include <unistd.h>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <string>
#include "macro/error_from_errno.hh"

    #define B_HAS_TERMINAL 1
    bool B_TtyOutput()
    {
        static const bool tty = isatty(STDOUT_FILENO);
        return tty;
    }
    inline bool B_Interactive()
    {
        return B_TtyOutput() && isatty(STDIN_FILENO);
    }
    bool B_VT()
    {
        const char* term = std::getenv("TERM");
        return B_TtyOutput() && term && *term && std::strcmp(term, "dumb");
    }
    void B_Write(const void* bytes, std::size_t n)
    {
        if(n && (std::fwrite(bytes, 1, n, stdout) != n || std::fflush(stdout))) B_ERROR_Errno();
    }

    static bool B_TtyCP437()
    {
#ifdef QBC_TTY_CP437
        return QBC_TTY_CP437 != 0;
#else
        // Do not call setlocale: BASIC numeric punctuation must not change.
        for(auto name : {"LC_ALL","LC_CTYPE","LANG"})
        {
            const char* value = std::getenv(name);
            if(!value || !*value) continue;
            std::string locale(value);
            auto first = locale.find('.');
            if(first != std::string::npos) locale.erase(0,first+1);
            auto modifier = locale.find('@');
            if(modifier != std::string::npos) locale.erase(modifier);
            for(char& c : locale) if(c>='A' && c<='Z') c+='a'-'A';
            return locale=="utf-8" || locale=="utf8";
        }
        return false;
#endif
    }

    // Only BASIC display bytes reach this function. Control sequences from
    // LOCATE, COLOR, etc. must bypass it. Keep BEL through CR as controls.
    static void B_WriteTtyText(const char* bytes, std::size_t n)
    {
        static const bool convert = B_TtyCP437();
        if(!convert) return B_Write(bytes,n);
        static constexpr unsigned short glyph[256] = {
            0x0020,0x263a,0x263b,0x2665,0x2666,0x2663,0x2660,0x0007,
            0x0008,0x0009,0x000a,0x000b,0x000c,0x000d,0x266b,0x263c,
            0x25ba,0x25c4,0x2195,0x203c,0x00b6,0x00a7,0x25ac,0x21a8,
            0x2191,0x2193,0x2192,0x2190,0x221f,0x2194,0x25b2,0x25bc,
            0x0020,0x0021,0x0022,0x0023,0x0024,0x0025,0x0026,0x0027,
            0x0028,0x0029,0x002a,0x002b,0x002c,0x002d,0x002e,0x002f,
            0x0030,0x0031,0x0032,0x0033,0x0034,0x0035,0x0036,0x0037,
            0x0038,0x0039,0x003a,0x003b,0x003c,0x003d,0x003e,0x003f,
            0x0040,0x0041,0x0042,0x0043,0x0044,0x0045,0x0046,0x0047,
            0x0048,0x0049,0x004a,0x004b,0x004c,0x004d,0x004e,0x004f,
            0x0050,0x0051,0x0052,0x0053,0x0054,0x0055,0x0056,0x0057,
            0x0058,0x0059,0x005a,0x005b,0x005c,0x005d,0x005e,0x005f,
            0x0060,0x0061,0x0062,0x0063,0x0064,0x0065,0x0066,0x0067,
            0x0068,0x0069,0x006a,0x006b,0x006c,0x006d,0x006e,0x006f,
            0x0070,0x0071,0x0072,0x0073,0x0074,0x0075,0x0076,0x0077,
            0x0078,0x0079,0x007a,0x007b,0x007c,0x007d,0x007e,0x2302,
            0x00c7,0x00fc,0x00e9,0x00e2,0x00e4,0x00e0,0x00e5,0x00e7,
            0x00ea,0x00eb,0x00e8,0x00ef,0x00ee,0x00ec,0x00c4,0x00c5,
            0x00c9,0x00e6,0x00c6,0x00f4,0x00f6,0x00f2,0x00fb,0x00f9,
            0x00ff,0x00d6,0x00dc,0x00a2,0x00a3,0x00a5,0x20a7,0x0192,
            0x00e1,0x00ed,0x00f3,0x00fa,0x00f1,0x00d1,0x00aa,0x00ba,
            0x00bf,0x2310,0x00ac,0x00bd,0x00bc,0x00a1,0x00ab,0x00bb,
            0x2591,0x2592,0x2593,0x2502,0x2524,0x2561,0x2562,0x2556,
            0x2555,0x2563,0x2551,0x2557,0x255d,0x255c,0x255b,0x2510,
            0x2514,0x2534,0x252c,0x251c,0x2500,0x253c,0x255e,0x255f,
            0x255a,0x2554,0x2569,0x2566,0x2560,0x2550,0x256c,0x2567,
            0x2568,0x2564,0x2565,0x2559,0x2558,0x2552,0x2553,0x256b,
            0x256a,0x2518,0x250c,0x2588,0x2584,0x258c,0x2590,0x2580,
            0x03b1,0x00df,0x0393,0x03c0,0x03a3,0x03c3,0x00b5,0x03c4,
            0x03a6,0x0398,0x03a9,0x03b4,0x221e,0x03c6,0x03b5,0x2229,
            0x2261,0x00b1,0x2265,0x2264,0x2320,0x2321,0x00f7,0x2248,
            0x00b0,0x2219,0x00b7,0x221a,0x207f,0x00b2,0x25a0,0x00a0,
        };
        std::string text;
        for(std::size_t i=0; i<n; ++i)
        {
            unsigned byte=static_cast<unsigned char>(bytes[i]);
            unsigned u=glyph[byte];
            if(u==byte && byte<128 && text.empty()) continue;
            if(text.empty()) { text.reserve(n); text.append(bytes,i); }
            if(u<128) text+=char(u);
            else
            {
                if(u<2048) text+=char(0xc0 | (u>>6));
                else
                {
                    text+=char(0xe0 | (u>>12));
                    text+=char(0x80 | ((u>>6)&63));
                }
                text+=char(0x80 | (u&63));
            }
        }
        if(text.empty()) B_Write(bytes,n);
        else B_Write(text.data(),text.size());
    }

    struct B_TtyAttrs
    {
        int fg=7, bg=0;
        bool hidden=false;
        ~B_TtyAttrs() { restore(); }
        void restore()
        {
            if(fg!=7 || bg!=0) std::fputs("\033[0m",stdout);
            if(hidden) std::fputs("\033[?25h",stdout);
            if(fg!=7 || bg!=0 || hidden) std::fflush(stdout);
            fg=7; bg=0; hidden=false;
        }
        void color(int f,int b)
        {
            if(f==fg && b==bg) return;
            static const int dos[] = {0,4,2,6,1,5,3,7};
            char buf[32];
            int len = std::snprintf(buf,sizeof buf,"\033[%d;%dm",
                (f&8 ? 90 : 30)+dos[f&7], (b&8 ? 100 : 40)+dos[b&7]);
            B_Write(buf,len);
            fg=f; bg=b;
        }
    };
    static B_TtyAttrs B_Attrs;
