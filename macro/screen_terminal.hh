#include "macro/screen_base.hh"

#include <slang.h>
#include <termio.h>

#include <signal.h>
#include <algorithm>

    class TerminalScreen* term = nullptr;

    extern "C" { static void SlangUpdate(int); }

    class TerminalScreen: public Screen
    {
        struct Page
        {
            std::vector<unsigned short> contents;
            std::pair<int,int> cursorpos;
        };
        std::vector<Page> pages;
        int apage, vpage;
    public:
        TerminalScreen()
            : Screen(),
              pages(8),
              apage(0), vpage(0)
        {
            fgc=7; bgc=0;
            SLsmg_init_smg ();
            SLsig_unblock_signals();
            term = this;
            signal(SIGWINCH, SlangUpdate);
            /*for(unsigned b=0; b<16; ++b)
                for(unsigned f=0; f<16; ++f)
                {
                    unsigned bswapped = (b & 0xA) + 4*(b&1) + (b&4)/4;
                    unsigned fswapped = (f & 0xA) + 4*(f&1) + (f&4)/4;

                    SLtt_set_color_fgbg(b*16+f, fswapped, bswapped);
                }*/

            SLsmg_Newline_Behavior = SLSMG_NEWLINE_MOVES;

            SetPages(8);
            ResetViewPrint();
        }

        virtual ~TerminalScreen()
        {
            /*std::pair<int,int> pos = GetWinSize();
            pos.first  = 1;
            SetCursorPos(pos);*/

            signal(SIGWINCH, SIG_DFL);
            term = 0;

            // SLsmg_reset_smg();
            SLang_reset_tty();
        }

        /* Terminal specific */
        virtual std::pair<int,int> GetCursorPos()
        {
            std::pair<int,int> result = pages[apage].cursorpos;
            result.first  += 1;
            result.second += 1;
            return result;
        }

        virtual void SetCursorPos(const std::pair<int,int>& newpos)
        {
            const std::pair<int,int> size = GetWinSize();
            const std::pair<int,int>& win  = GetViewPrint();
            if(newpos.first < 1
            || newpos.second < 1
            || newpos.first > size.first
            || newpos.second > size.second
            || newpos.second < win.first
            || newpos.second > win.second) B_ERROR(5); // illegal function call

            std::pair<int,int> actualpos = newpos;
            actualpos.first  -= 1;
            actualpos.second -= 1;

            pages[apage].cursorpos = actualpos;
        }

        virtual void SetCursorVisibility(bool visible)
        {
        }

        virtual void SetCursorSize(int start, int stop)
        {
        }

        virtual int GetModeNumber() { return 0; }

        virtual void SetPages(int npages)
        {
            std::pair<int,int> siz = GetWinSize();

            const unsigned short clear_with = 0x20 | ((bgc*16 + fgc) << 8);
            pages.resize(npages);

            for(int n=0; n<npages; ++n)
                pages[n].contents.resize(siz.first * siz.second, clear_with);

            if(apage >= npages) SetAPage(0);
            if(vpage >= npages) SetVPage(0);
        }

        virtual void SetAPage(int pageno)
        {
            apage = pageno;
        }

        virtual void SetVPage(int pageno)
        {
            if(vpage != pageno)
            {
                vpage = pageno;

                ReRenderVpage();
            }
        }

        virtual std::pair<int,int> GetWinSize()
        {
            return std::pair<int,int> (SLtt_Screen_Cols, SLtt_Screen_Rows);
        }

        virtual std::pair<int,int> ReadScreen(int x,int y)
        {
            const std::pair<int,int> size = GetWinSize();
            if(x < 1
            || y < 1
            || x > size.first
            || y > size.second) B_ERROR(5); // illegal function call

            unsigned short res = pages[apage].contents[(x-1) + (y-1) * size.first];
            return std::pair<int,int>( res & 0xFF, res >> 8 );
        }

        virtual void SetWinSize(const std::pair<int,int>& newsize, bool approximate)
        {
        }

        virtual void OutS(const char* buffer, size_t nbytes)
        {
            int width = GetWinSize().first;
            std::pair<int,int> win  = GetViewPrint();
            win.first  -= 1;
            win.second -= 1;

            Page& p = pages[apage];
            std::pair<int,int>& cursor = p.cursorpos;

            for(std::size_t b=0; b<nbytes; ++b)
            {
                bool swapattr = false;
                char c = TranslateChar(buffer[b], swapattr);

                if(c == '\r' || c == '\n') // both do a cr+lf in QB
                {
                CRLF:;
                    cursor.first = 0;
                    cursor.second += 1;
                    if(cursor.second > win.second)
                    {
                        ScrollRegion(win.first, win.second, -1);
                        cursor.second -= 1;
                    }
                }
                else if(c == '\b')
                {
                    if(cursor.first > 0) --cursor.first;
                }
                else if(c == '\t')
                {
                    while(cursor.first & 7) ++cursor.first;
                WrapCheck:
                    if(cursor.first >= width) goto CRLF;
                }
                else
                {
                    if(swapattr)
                        p.contents[cursor.first + width*cursor.second] =
                            ((bgc + (fgc*16)) << 8) | (unsigned char)c;
                    else
                        p.contents[cursor.first + width*cursor.second] =
                            ((fgc + (bgc*16)) << 8) | (unsigned char)c;
                    ++cursor.first;
                    goto WrapCheck;
                }
            }
        }

        virtual void ScreenPOKE(int x,int y, int colorflag, int value)
        {
            if(x < 1 || y < 1) return;
            std::pair<int,int> siz = GetWinSize();
            if(x > siz.first || y > siz.second) return;

            Page& p = pages[0];

            unsigned short& cell = p.contents[ (y-1) * siz.first + (x-1) ];

            if(colorflag)
                cell = (cell & 0xFF) + (value << 8);
            else
                cell = (cell & 0xFF00) + value;

            /*if(vpage == 0) ReRenderVpage();
            */
        }

        virtual void ClearEntireScreen()
        {
            ScrollRegion(0, GetWinSize().second-1, GetWinSize().second);

            int firstline = GetViewPrint().first;

            pages[apage].cursorpos.first  = 0;
            pages[apage].cursorpos.second = 0;

            if(apage == vpage) ReRenderVpage();
        }

        virtual void ClearText(int firstline, int lastline)
        {
            int scroll_amount = (lastline-firstline)+2;
            ScrollRegion(firstline-1, lastline-1, -scroll_amount);

            pages[apage].cursorpos.first  = 0;
            pages[apage].cursorpos.second = firstline-1;

            if(apage == vpage) ReRenderVpage();
        }

        void SizeChanged(const std::pair<int,int>& oldsize)
        {
            const std::pair<int,int> newsize = GetWinSize();

            const unsigned short clear_with = 0x20 | ((bgc*16+fgc) << 8);

            for(size_t n=0, npages=pages.size(); n<npages; ++n)
            {
                Page& p = pages[n];

                std::vector<unsigned short> newcontents(newsize.first * newsize.second);

                for(int pos=0, x=0; x<newsize.first; ++x)
                    for(int y=0; y<newsize.second; ++y)
                    {
                        newcontents[pos++] =
                            (  x < oldsize.first
                            && y < oldsize.second)
                            ? p.contents[x + oldsize.first * y]
                            : clear_with;
                    }
                newcontents.swap(p.contents);
                if(p.cursorpos.first  >= newsize.first)  p.cursorpos.first  = newsize.first-1;
                if(p.cursorpos.second >= newsize.second) p.cursorpos.second = newsize.second-1;
            }
            ReRenderVpage();
        }

        void ReRenderVpage()
        {
            const Page& p = pages[vpage];

            const std::pair<int,int> size = GetWinSize();

            // refresh screen contents
            for(int y=0; y<size.second; ++y)
            {
                int oldcolor=-1;
                int xbegin=0;
                std::string str;
                for(int x=0; x<size.first; ++x)
                {
                ReX:;
                    unsigned short c = p.contents[x + size.first * y];
                    int color = c >> 8;

                    int eol_len = 0;
                    for(int x2=x; x2<size.first; ++x2, ++eol_len)
                        if(p.contents[x2 + size.first * y] != (0x20 | (color << 8)))
                            break;

                    bool do_eol_optimization = x + eol_len >= size.first || eol_len >= 20;

                    if(color != oldcolor || do_eol_optimization)
                    {
                        if(!str.empty())
                        {
                            SLsmg_gotorc(y, xbegin);
                            SLsmg_set_color(oldcolor);
                            SLsmg_write_nchars(const_cast<char*> (str.c_str()), str.size());
                            str.clear();
                        }
                        xbegin = x;
                        oldcolor = color;
                    }

                    if(do_eol_optimization)
                    {
                        SLsmg_gotorc(y, x);
                        SLsmg_set_color(color);
                        SLsmg_erase_eol();

                        x += eol_len;
                        xbegin = x;
                        if(x >= size.first) break;
                        goto ReX;
                    }

                NotEOLpossible:
                    str += (char)(c & 0xFF);
                }
                if(!str.empty())
                {
                    SLsmg_gotorc(y, xbegin);
                    SLsmg_set_color(oldcolor);
                    SLsmg_write_nchars(const_cast<char*> (str.c_str()), str.size());
                }
            }

            SLsmg_set_color(fgc + (bgc*16));
            SLsmg_gotorc(p.cursorpos.second,
                         p.cursorpos.first);
            SLsmg_refresh();
        }

        void ScrollRegion(int firstline, int lastline, int direction)
        {
            Page& p = pages[apage];

            int width = GetWinSize().first;
            const unsigned short clear_with = ((bgc*16 + fgc) << 8) | 0x20;
            std::vector<unsigned short> empty_line(width, clear_with);

            if(direction < 0) /* scroll up */
            {
                for(int y=firstline; y<=lastline; ++y)
                {
                    int src_line = y - direction;
                    if(src_line < firstline || src_line > lastline)
                        std::copy(&empty_line[0],
                                  &empty_line[width],
                                  &p.contents[y * width]);
                    else
                        std::copy(&p.contents[src_line * width],
                                  &p.contents[(src_line+1)*width],
                                  &p.contents[y * width]);
                }
            }
            else if(direction > 0) /* scroll down */
            {
                for(int y=lastline; y>=firstline; --y)
                {
                    int src_line = y - direction;
                    if(src_line < firstline || src_line > lastline)
                        std::copy(&empty_line[0],
                                  &empty_line[width],
                                  &p.contents[y * width]);
                    else
                        std::copy(&p.contents[src_line * width],
                                  &p.contents[(src_line+1)*width],
                                  &p.contents[y * width]);
                }
            }
        }

        virtual void ValidateColor(int color)
        {
            if(color > 15 || color < 0) B_ERROR(5); // illegal function call
        }

        virtual void ClearGFXport() { } // nop
        virtual void SetPalette(int index, int value)
        {
            /* TODO */
        }
        virtual void Hline(int,int,int,unsigned) { B_ERROR(5); }
        virtual void Vline(int,int,int,unsigned) { B_ERROR(5); }
        virtual unsigned GetPixel(int,int)       { B_ERROR(5); }
        virtual void SetPixel(int,int,unsigned)  { B_ERROR(5); }

        virtual std::string Inkeys(bool wait); // INKEY$
        virtual int RawInput();                // INP(&H60)
    private:
        static char TranslateChar(char c, bool& swapattr)
        {
            switch( (unsigned char) c)
            {
                case 219: swapattr=true; return 0x20;
                case 220: return 'z';
                case 223: return '²';
            }
            return c;
        }
    };

    void Term_Init();
    void Term_Done();

    extern "C" {
        static void SlangUpdate(int)
        {
            std::pair<int,int> oldsize = term->GetWinSize();

            SLtt_get_screen_size();
            signal(SIGWINCH, SlangUpdate);

            term->SizeChanged(oldsize);
        }
        static void SigIntHandler(int)
        {
            Term_Done();
            signal(SIGINT, SIG_DFL);
            raise(SIGINT);
        }
        /*static void SigStopHandler(int)
        {
            SLsmg_suspend_smg();
            signal(SIGTSTP, SigStopHandler);
            raise(SIGSTOP);
        }*/
        static void SigContHandler(int)
        {
            //if(!SLsmg_resume_smg()) return;
            Term_Done();
            Term_Init();
            if(term)
            {
                SLsmg_touch_screen();
                term->ReRenderVpage();
            }
        }
    }

    static struct termio back;

    void Term_Init()
    {
        ioctl(0, TCGETA, &back);
        SLtt_get_terminfo();
        SLkp_init();
        SLang_init_tty(-1/*don't change intr*/, 1/*enable xon/xoff*/, 0);
        signal(SIGINT, SigIntHandler);
        //signal(SIGTSTP, SigStopHandler);
        signal(SIGCONT, SigContHandler);
        SLtty_set_suspend_state(1);

        static const char *const colours[16] =
        {
            "black","blue","green","cyan","red","magenta","brown","lightgray",
            "gray","brightblue","brightgreen","brightcyan",
            "brightred","brightmagenta","yellow","white"
        };
        for(unsigned b=0; b<16; ++b)
            for(unsigned f=0; f<16; ++f)
                SLtt_set_color(b*16+f, NULL,
                    const_cast<char *>(colours[f]),
                    const_cast<char *>(colours[b]));
    }

    void Term_Done()
    {
        SLang_reset_tty();
        ioctl(0, TCSETA, &back);
    }

    void B_RerenderTextScreen()
    {
        if(term) term->ReRenderVpage();
    }


    #define GFX_INIT_REQUIRED 1

    void GFX_Init()
    {
        Term_Init();
        OtherScreens[0] = std::make_shared<TerminalScreen>();
        CurScreen = OtherScreens[0];
    }
    void GFX_Done()
    {
        OtherScreens.clear();
        CurScreen = nullptr;
        Term_Done();
    }

    int TerminalScreen::RawInput()                         // INP(&H60)
    {
        // TODO
        return 0;
    }
