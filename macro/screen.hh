#include "macro/tty.hh"
#include "macro/ui_service.hh"
#include <vector>
#include <algorithm>
#include <memory> // shared_ptr
#include <utility> // pair
#include <optional>

    enum class ColorMode
    {
        mono,  // Mono:      0..1   colors
        CGA,   // CGA:       0..3   colors
        EGA,   // EGA:       0..15  colors
        S10,   // Screen 10: 0..3   colors (off, on, blink, bright)
        S13,   // Screen 13: 0..255 colors
        RGB32, // RGB32 modes
    };

    class Screen
    {
    public:
        Screen()
        {
            in_terminal=true;
            pages.resize(1);
            TextDimensions={80,25};
            view_print={1,25};
            pages[0].cursor_position={1,1};
            pages[0].TextBuffer.assign(80*25, TextSlot{7,0,' '});
        }
        struct TextSlot;
        void (*paint)(Screen&,int,int,TextSlot) = nullptr;
        bool dirty=false, key_row_reserved=false;
        bool terminal() const { return in_terminal && B_VT(); }
        std::pair<int,int> ReadScreen(int x,int y);

        ~Screen() {}

        // Configure the screen to render text. Will basically set a graphics mode with text-only support.
        void ReconfigureTextOnly(unsigned width, unsigned height); // always EGA mode

        // Configure the screen to render text and graphics.
        void ReconfigureGraphics(unsigned width, unsigned height,
                                 unsigned fontwidth, unsigned fontheight,
                                 unsigned borderwidth,
                                 ColorMode mode);

        void SetForegroundColor(int c) { fgc = VerifyColor(c); }
        void SetBackgroundColor(int c) { bgc = VerifyColor(c); }
        void SetBorderColor(int c);
        inline int GetForegroundColor() const { return fgc; }
        inline int GetBackgroundColor() const { return bgc; }

        // Older indexed-mode primitives accepted -1 as their default-color
        // marker. Keep that behavior, but distinguish explicit packed white
        // from an omitted argument on RGB32 screens.
        bool HasColor(const std::optional<int>& color) const
            { return color && (*color != -1 || colormode == ColorMode::RGB32); }
        int ColorOr(const std::optional<int>& color,int fallback) const
            { return HasColor(color) ? *color : fallback; }

        std::pair<int,int> GetCursorPos();
        void SetCursorPos(const std::pair<int,int>& );
        void SetCursorVisibility(bool visible);
        void SetCursorSize(int start, int stop) { cursor_type = {start,stop}; }
        void OutS(const char* buffer, std::size_t nbytes,bool echo=true);
        void ScreenPOKE(int x,int y, bool colorflag, int value);

        // DOS-compatible keyboard input.
        std::string Inkeys(bool wait);

        // Scancode input.
        int RawInput()
        {
            B_ServiceUI(true);
            static int last = 0;
            if(!B_ScanBytes.empty())
            {
                last = B_ScanBytes.front();
                B_ScanBytes.pop_front();
            }
            return last;
        }

        void ClearTextLine(int line);

        void SetPalette(int index, int color)
        {
            if(unsigned(index) >= Palette.size()) return;
            Palette[index] = color;
            dirty = true;
        }

        class CircleRenderer;
        void Paint(std::pair<int,int> coord, int color, int edge);

        // Graphics primitives: None of these do any bound checking. They do validate the color though.
        // They also do not do window translation.
        void Hline(int /*y*/, int /*x1*/,int /*x2*/, int /*color*/); // x1 <= x2
        void Vline(int /*x*/, int /*y1*/,int /*y2*/, int /*color*/); // y1 <= y2
        void SetPixel(int /*x*/,int /*y*/, int /*color*/);
        int GetPixel(int /*x*/,int /*y*/);
        void GraphicsQueueFlush() { B_ServiceUI(true); }

        void SetGFXview(const std::pair<std::pair<int,int>, std::pair<int,int> >&);

        std::pair<int,int> GetViewPrint() const { return view_print; }
        const std::pair<std::pair<int,int>, std::pair<int,int> >& GetGFXview() const { return gfx_view; }

    private:
        int VerifyColor(int c)
        {
            // RGB32 stores packed bits; a negative signed representation
            // (including -1/0xFFFFFFFF) is a valid color in that mode.
            if(colormode == ColorMode::RGB32) return c;
            if(c < 0 || (in_terminal && c>31) || (!Palette.empty() && unsigned(c) >= Palette.size())) [[unlikely]]
            {
                B_ERROR_ARGS(5, c);
            }
            return c;
        }
        void RenderGraphicsCharacter(int forecolor, int backcolor, int chr, int x,int y, bool with_cursor);
        void AddModifiedRegion(int,int,int,int) { dirty=true; }

    public:
        void UpdateViewAndWindow();

        template<typename T1,typename T2>
        std::pair<int,int> TranslateCoord(T1 x,T2 y);

        template<typename T1,typename T2>
        std::pair<int,int> TranslateCoord(bool step, T1 x,T2 y);
    public:
        struct TextSlot { uint_least32_t f, b; unsigned char ch; };

        struct Page
        {
            std::pair<int,int> cursor_position;
            std::vector<TextSlot> TextBuffer;
            std::vector<uint_least32_t> GraphicsBuffer;
        };
        std::vector<Page> pages;

        std::pair< std::pair<int,int>,     std::pair<int,int>     > gfx_view;
        std::pair< std::pair<float,float>, std::pair<float,float> > gfx_window;
        std::pair<int, int> cursor_type, view_print;
        std::pair<float,float> last_coord;

        bool gfx_window_set  = false; // Has WINDOW been set?
        bool gfx_view_screen = false; // Was the last VIEW a VIEW SCREEN?
        std::pair<float,float> gfx_coordinate_mul, gfx_coordinate_add;
        bool gfx_coordinate_transformation_needed = false;

        bool graphicsmode = false, in_terminal = false;
        bool cursor_visible = true;

        std::vector<uint_least32_t> Palette, DefaultPalette;
        std::pair<int,int> TextDimensions, FontDimensions, GraphicsDimensions;

        ColorMode colormode = ColorMode::EGA;
        const unsigned char* font = nullptr;
        unsigned border, stride; // border width, line width including border
        unsigned fgc=7, bgc=0;  // colors
        unsigned active_page=0, visible_page=0;
    };

    std::shared_ptr<Screen> CurScreen = std::make_shared<Screen>();

    inline std::pair<int,int> Screen::GetCursorPos() { return pages[active_page].cursor_position; }

    inline std::pair<int,int> Screen::ReadScreen(int x,int y)
    {
        auto [w,h]=TextDimensions;
        if(x<1 || y<1 || x>w || y>h) B_ERROR(5);
        auto cell=pages[active_page].TextBuffer[(y-1)*w+x-1];
        return {cell.ch, int((cell.b<<4) | (cell.f&15))};
    }

    inline void Screen::ScreenPOKE(int x,int y,bool colorflag,int value)
    {
        auto [w,h] = TextDimensions;
        if(x<1 || x>w || y<1 || y>h) return;
        auto& cell = pages[active_page].TextBuffer[(y-1)*w+x-1];
        if(colorflag) { cell.f = value & 15; cell.b = (value >> 4) & 15; }
        else cell.ch = value;
        if(paint) paint(*this,x-1,y-1,cell);
        dirty = true;
    }

    void Screen::SetCursorPos(const std::pair<int,int>& pos)
    {
        auto [x,y]=pos;
        if(x<1 || y<1 || x>TextDimensions.first || y>TextDimensions.second) B_ERROR(5);
        pages[active_page].cursor_position=pos;
        if(terminal())
        {
            char buf[32];
            int n=std::snprintf(buf,sizeof buf,"\033[%d;%dH",y,x);
            B_Write(buf,n);
        }
    }
    inline void Screen::SetCursorVisibility(bool visible)
    {
        cursor_visible=visible;
        if(terminal())
        {
            B_Write(visible ? "\033[?25h" : "\033[?25l",6);
            B_Attrs.hidden=!visible;
        }
    }
    inline void Screen::ClearTextLine(int y)
    {
        auto [w,h]=TextDimensions;
        if(y<1 || y>h) B_ERROR(5);
        if(terminal())
        {
            B_Attrs.color(fgc,bgc);
            SetCursorPos({1,y});
            B_Write("\033[2K",4);
        }
        for(int x=0;x<w;++x)
        {
            TextSlot blank{fgc,bgc,' '};
            pages[active_page].TextBuffer[(y-1)*w+x]=blank;
            if(paint) paint(*this,x,y-1,blank);
        }
    }

    inline void Screen::OutS(const char* bytes, std::size_t n,bool echo)
    {
        auto& page=pages[active_page];
        auto& cells=page.TextBuffer;
        auto& [x,y]=page.cursor_position;
        const int w=TextDimensions.first;
        if(echo && in_terminal && B_TtyOutput())
        {
            if(terminal()) B_Attrs.color(fgc,bgc);
            B_WriteTtyText(bytes,n);
        }
        for(std::size_t i=0;i<n;++i)
        {
            unsigned char ch=bytes[i];
            if(ch=='\r') { x=1; continue; }
            if(ch=='\b') { if(x>1) --x; continue; }
            if(ch!='\n')
            {
                TextSlot c{fgc,bgc,ch};
                cells[(y-1)*w+x-1]=c;
                if(paint) paint(*this,x-1,y-1,c);
                if(++x<=w) continue;
            }
            x=1;
            if(y<view_print.second) { ++y; continue; }
            auto first=cells.begin()+(view_print.first-1)*w;
            auto last=cells.begin()+view_print.second*w;
            std::move(first+w,last,first);
            std::fill(last-w,last,TextSlot{fgc,bgc,' '});
            if(paint)
            {
                auto& pixels=page.GraphicsBuffer;
                unsigned row=stride*FontDimensions.second;
                auto top=pixels.begin()+(view_print.first-1)*row;
                auto bottom=pixels.begin()+view_print.second*row;
                std::move(top+row,bottom,top);
                std::fill(bottom-row,bottom,bgc);
                dirty=true;
            }
        }
    }
