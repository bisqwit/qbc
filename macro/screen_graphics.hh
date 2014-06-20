#include <vector>
#include <utility>

#include <deque>
#include <thread>
#include <memory>

#include <SDL.h>

#include "macro/likely.hh"

    SDL_Surface* volatile surface = nullptr;
    std::unique_ptr<std::thread> gfx_updater(nullptr);
    volatile bool AutoUpdateEnabled   = true;
    volatile bool AutoUpdateRequested = false;

    #define P(rgb) { (rgb)>>16, ((rgb)>>8)&0xFF, (rgb)&0xFF, 0 }
    static const SDL_Color monocolors[2] =
    { P(0x000000), P(0xFFFFFF) };

    static const SDL_Color cgacolors[4] =
    { P(0x000000), P(0x00AAAA), P(0xAA00AA), P(0xAAAAAA) };

    static const SDL_Color egacolors[16] =
    { P(0x000000), P(0x0000AA), P(0x00AA00), P(0x00AAAA),
      P(0xAA0000), P(0xAA00AA), P(0xAA55AA), P(0xAAAAAA),
      P(0x555555), P(0x5555FF), P(0x55FF55), P(0x55FFFF),
      P(0xFF5555), P(0xFF55FF), P(0xFF55FF), P(0xFFFFFF)
    };

    #undef P

    /* How palettes and colors work */
    enum { CM_Mono=1,  // Mono:      0..1 colors
           CM_CGA=2,   // CGA:       0..3 colors
           CM_EGA=3,   // EGA:       0..15 colors
           CM_S10=4,   // Screen 10: 0..3 colors (off,on,blink,bright)
           CM_S13=5,   // Screen 13: 0..255 colors
           CM_RGB32=6,

           CM_Mask = 0x0F,

           PM_Mono=0x10,    // Mono:      no palette
           PM_S10=0x20,     // Screen 10: 0..8 colors (/3 = blinkfrom, %3 = blinkto) (off,on,bright)
           PM_EGA=0x30,     // EGA:       16 colors
           PM_EGA64=0x40,   // EGA:       64 colors (ega8color + ega8color (sum))
           PM_VGA=0x50,     // VGA:       64*64*64 colors

           PM_Mask = 0xF0
         };

    void PaletteTranslate(unsigned cpmode, int value, SDL_Color& result)
    {
        //fprintf(stderr, "PaletteTransalte cpmode=%d, high=%d\n", cpmode, (cpmode/10)*10);
        switch(cpmode & PM_Mask)
        {
            case PM_Mono: B_ERROR(5); break;
            case PM_S10:
            {
                int from_level = (value % 3);
                int to_level   = (value / 3);
                int gray_level = (from_level + to_level) * 256 / 4;
                /* FIXME: should do blinking here... but. */
                result.r = gray_level;
                result.g = gray_level;
                result.b = gray_level;
                break;
            }
            case PM_EGA:
            {
                result = egacolors[value];
                break;
            }
            case PM_EGA64:
            {
                unsigned a = value & 7;
                unsigned b = value >> 3;
                result.r = std::min(255, egacolors[a].r + egacolors[b].r);
                result.g = std::min(255, egacolors[a].g + egacolors[b].g);
                result.b = std::min(255, egacolors[a].b + egacolors[b].b);
                break;
            }
            case PM_VGA:
            {
                result.r = ((value%256)   )*256/64;
                result.g = ((value>>8)%256)*256/64;
                result.b = ((value>>16)   )*256/64;
                break;
            }
        }
    }

    void B_Stmt_DISPLAY();

    void DoAutoUpdate()
    {
        SDL_LockSurface(surface);
        SDL_Flip(surface);
        SDL_UnlockSurface(surface);
        AutoUpdateRequested = false;
    }

    inline void DoAutoUpdateIfRequested()
    {
        if(unlikely(AutoUpdateRequested))
            DoAutoUpdate();
    }

    void AutoUpdater()
    {
        while(AutoUpdateEnabled)
        {
            SDL_Delay(1000/60); // 60 fps
            AutoUpdateRequested = true;
        }
    }

    class GraphicScreen: public Screen
    {
    private:
        unsigned cpmode;
        unsigned ncolors;
        unsigned npalette;
        int modenumber;
    private:
        struct Page
        {
            std::vector<unsigned short> contents;
            std::pair<int,int> cursorpos;
        };
        std::vector<Page> pages;
        int apage, vpage;
    public:
        GraphicScreen()
        {
            SDL_Init(SDL_INIT_VIDEO);
            SDL_EnableUNICODE(1);
            modenumber = -1;
        }

        virtual ~GraphicScreen()
        {
            if(gfx_updater)
            {
                AutoUpdateEnabled = false;
                gfx_updater->join();
                gfx_updater.reset(nullptr);
            }
            SDL_QuitSubSystem(SDL_INIT_VIDEO);
        }

        virtual std::pair<int,int> GetCursorPos()
        {
            // TODO
        }
        virtual void SetCursorPos(const std::pair<int,int>& newpos)
        {
            // TODO
        }
        virtual void SetCursorVisibility(bool visible)
        {
            // TODO
        }
        virtual void SetCursorSize(int start, int stop)
        {
            // TODO
        }
        virtual void SetPages(int npages)
        {
            // TODO
        }
        virtual void SetAPage(int pageno)
        {
            // TODO
        }
        virtual void SetVPage(int pageno)
        {
            // TODO
        }
        virtual std::pair<int,int> GetWinSize()
        {
            // TODO
        }
        virtual std::pair<int,int> ReadScreen(int x,int y)
        {
            return {0x20, 0x20}; // Dummy: return space
        }

        virtual void SetWinSize(const std::pair<int,int>& newsize, bool approximate)
        {
            // TODO
        }
        virtual void OutS(const char* buffer, size_t nbytes)
        {
            // TODO text output
        }
        virtual void SetBorderColor(int border)
        {
            // TODO
        }

        virtual void ScreenPOKE(int x,int y, int colorflag, int value)
        {
            if((cpmode & CM_Mask) != CM_RGB32)
            {
                // 8-bit surfaces
                unsigned char* target = (unsigned char*)surface->pixels;
                target[y * GetGFXresolution().first + x] = value;

                DoAutoUpdateIfRequested();
            }
        }
        virtual void ClearEntireScreen()
        {
            auto p = GetGFXresolution();
            unsigned num_pixels = p.first * p.second;
            unsigned color = GetBGC();
            if((cpmode & CM_Mask) == CM_RGB32)
            {
                // 32-bit surface
                uint32_t* target = (uint32_t*)surface->pixels;
                for(unsigned a=0; a<num_pixels; ++a)
                    target[a] = color;
            }
            else
            {
                // 8-bit surface
                unsigned char* target = (unsigned char*)surface->pixels;
                for(unsigned a=0; a<num_pixels; ++a)
                    target[a] = color;
            }

            DoAutoUpdateIfRequested();
        }
        virtual void ClearText(int firstline, int lastline)
        {
            unsigned text_height = 8; // FIXME

            int y1 = (firstline-1) * text_height;
            int y2 = lastline * text_height - 1;
            int width = GetGFXresolution().first;
            unsigned color = GetBGC();

            for(int y = y1; y < y2; ++y)
                Hline(0, width-1, y, color);
        }

        virtual void SetGFXresolution(int xs,int ys, unsigned cpmode)
        {
            this->cpmode = cpmode;

            if(surface) B_Stmt_DISPLAY(); // deletes the current display-thread

            surface = SDL_SetVideoMode(xs,ys, (cpmode % 10) == CM_RGB32 ? 32 : 8, 0);
            SDL_WM_SetCaption("QuickBASIC application", 0);

            SetNewResolution(xs,ys);

            /* Set maximum allowed value for COLOR command and the default palette */
            switch(cpmode & CM_Mask)
            {
                case CM_Mono: ncolors = 2;
                    SDL_SetColors(surface, const_cast<SDL_Color*>(monocolors), 0, 2);
                    break;
                case CM_CGA:  ncolors = 4;
                    SDL_SetColors(surface, const_cast<SDL_Color*>(cgacolors), 0, 4);
                    break;
                case CM_EGA:  ncolors = 16;
                    SDL_SetColors(surface, const_cast<SDL_Color*>(egacolors), 0, 16);
                    break;
                case CM_S10:  ncolors = 4;
                    break;
                case CM_S13:  ncolors = 256;
                {
                    SDL_Color mode13palette[256] {};
                    /* MODE 13h (SCREEN 13) palette consists of:
                     *   00..0F: EGA palette
                     *   10..1F: Gradient from black to white
                     *   20..37: Hue scale blue..magenta..red..yellow..green..cyan..(blue)
                     *   38..4F: Hue scale (saturation=-1) = 49.2% mixed with white
                     *   50..67: Hue scale (saturation=-2) = 71.4% mixed with white
                     *   68..7F: Hue scale (saturation=0,  brightness=-1) = 44.4% brightness
                     *   80..97: Hue scale (saturation=-1, brightness=-1)
                     *   98..AF: Hue scale (saturation=-2, brightness=-1)
                     *   B0..C7: Hue scale (saturation=0,  brightness=-2) = 25.4% brightness
                     *   C8..DF: Hue scale (saturation=-1, brightness=-2)
                     *   E0..F7: Hue scale (saturation=-2, brightness=-2)
                     *   F8..FF: black
                     */
                    for(unsigned n=1; n<16; ++n) mode13palette[n] = egacolors[n];
                    for(unsigned n=17; n<32; ++n) { int gray = (n-16)*255/15; Uint8 g=gray;
                                                    SDL_Color c = { g,g,g, 0 };
                                                    mode13palette[n] = c; }
                    for(unsigned n=32, lightness=0; lightness<3; ++lightness)
                        for(unsigned whiteness=0; whiteness<3; ++whiteness)
                            for(unsigned hue=0; hue<24; ++hue, +n)
                            {
                                static const double whitelevels[3] = { 0x00/63.0, 0x1F/63.0, 0x2D/63.0 };
                                static const double lightlevels[3] = { 0x3F/63.0, 0x1C/63.0, 0x10/63.0 };
                                double white = whitelevels[whiteness], light = lightlevels[lightness];

                                static const unsigned char shifts[24] =
                                    { 0,1,2,3, 4,4,4,4, 4,4,4,4,
                                      4,3,2,1, 0,0,0,0, 0,0,0,0 };

                                double rshift = (shifts[(hue+0) %24] * (1-white) + 4 * white) * light;
                                double gshift = (shifts[(hue+16)%24] * (1-white) + 4 * white) * light;
                                double bshift = (shifts[(hue+8) %24] * (1-white) + 4 * white) * light;

                                mode13palette[n].r = (int)(rshift * 255 / 4.0 + 0.5);
                                mode13palette[n].g = (int)(rshift * 255 / 4.0 + 0.5);
                                mode13palette[n].b = (int)(rshift * 255 / 4.0 + 0.5);
                            }

                    SDL_SetColors(surface, mode13palette, 0, 256);
                    break;
                }
                case CM_RGB32: ncolors = 0x7FFFFFFF; break;
            }

            /* Set maximum allowed value for PALETTE command */
            switch(cpmode & PM_Mask)
            {
                case PM_Mono:  npalette = 0; break;
                case PM_S10:   npalette = 9; break;
                case PM_EGA:   npalette = 16; break;
                case PM_EGA64: npalette = 64; break;
                case PM_VGA:   npalette = 0x1000000; break;
            }

            AutoUpdateEnabled = true;
            if(!gfx_updater)
                gfx_updater.reset(new std::thread(AutoUpdater));
        }

        virtual void ValidateColor(int color)
        {
            if(color < 0 || color >= (int)ncolors) B_ERROR(5);
        }

        virtual void FailIfNotGraphicsMode() { }

        virtual void SetPalette(int index, int value)
        {
            //fprintf(stderr, "SetPalette(%d,0x%X) -- cpmode=%d, ncolors=%d, npalette=%d\n", index,value,cpmode,ncolors, npalette);
            if(index >= ncolors || value >= npalette || index < 0 || value < 0) B_ERROR(5);
            SDL_Color color;
            PaletteTranslate(cpmode, value, color);
            SDL_SetColors(surface, &color, index, 1);

            DoAutoUpdateIfRequested();
        }

        virtual void SetPixel(int x,int y, unsigned color)
        {
            const std::pair<std::pair<int,int>, std::pair<int,int> >& view = GetGFXview();

            /*if(GFXviewSet
            && (x < view.first.first || y < view.first.second
             || x >= view.second.first || y >= view.second.second)) return;*/

            if((cpmode & CM_Mask) == CM_RGB32)
            {
                uint32_t* target = (uint32_t*)surface->pixels;
                target[y * GetGFXresolution().first + x] = color;
            }
            else
            {
                unsigned char* target = (unsigned char*)surface->pixels;
                target[y * GetGFXresolution().first + x] = color;
            }

            DoAutoUpdateIfRequested();
        }
        virtual void Hline(int x1,int x2, int y, unsigned color)
        {
            const std::pair<std::pair<int,int>, std::pair<int,int> >& view = GetGFXview();

            if((cpmode & CM_Mask) == CM_RGB32)
            {
                uint32_t* target = (uint32_t*)surface->pixels;
                for(int x=x1; x<=x2; ++x)
                    target[y * GetGFXresolution().first + x] = color;
            }
            else
            {
                unsigned char* target = (unsigned char*)surface->pixels;
                for(int x=x1; x<=x2; ++x)
                    target[y * GetGFXresolution().first + x] = color;
            }

            DoAutoUpdateIfRequested();
        }

        virtual void Vline(int y1,int y2, int x, unsigned color)
        {
            const std::pair<std::pair<int,int>, std::pair<int,int> >& view = GetGFXview();

            if((cpmode & CM_Mask) == CM_RGB32)
            {
                uint32_t* target = (uint32_t*)surface->pixels;
                for(int y=y1; y<=y2; ++y)
                    target[y * GetGFXresolution().first + x] = color;
            }
            else
            {
                unsigned char* target = (unsigned char*)surface->pixels;
                for(int y=y1; y<=y2; ++y)
                    target[y * GetGFXresolution().first + x] = color;
            }

            DoAutoUpdateIfRequested();
        }

        virtual unsigned GetPixel(int x,int y)
        {
            const std::pair<std::pair<int,int>, std::pair<int,int> >& view = GetGFXview();

            if(GFXviewSet
            && (x < view.first.first || y < view.first.second
             || x >= view.second.first || y >= view.second.second)) return 0;

            if((cpmode & CM_Mask) == CM_RGB32)
            {
                uint32_t* target = (uint32_t*)surface->pixels;
                return target[y * GetGFXresolution().first + x];
            }
            else
            {
                unsigned char* target = (unsigned char*)surface->pixels;
                return target[y * GetGFXresolution().first + x];
            }
        }

        virtual int GetModeNumber() { return modenumber; }
        virtual void SetModeNumber(int m) { modenumber = m; }

        virtual std::string Inkeys(bool wait); // INKEY$
        virtual int RawInput();                // INP(&H60)
    };

    void B_Stmt_DISPLAY()
    {
        if(surface)
        {
            if(gfx_updater)
            {
                AutoUpdateEnabled = false;
                gfx_updater->join();
                gfx_updater.reset(nullptr);
            }
            DoAutoUpdate();
        }
    }
