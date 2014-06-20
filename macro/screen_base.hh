#include <algorithm>
#include <utility>
#include <cstdio> // for size_t
#include <map>    // map (OtherScreens)
#include <memory> // shared_ptr (CurScreen;OtherScreens)

    class Screen
    {
    protected:
        int fgc, bgc;
    public:
        Screen(): fgc(1), bgc(0) { }

        virtual ~Screen() { }

        /* Terminal specific */
        virtual std::pair<int,int> GetCursorPos() = 0; // x, y
        virtual void SetCursorPos(const std::pair<int,int>& newpos) = 0; // x, y
        virtual void SetCursorVisibility(bool visible) = 0;
        virtual void SetCursorSize(int start, int stop) = 0;

        virtual void SetPages(int npages) = 0;
        virtual void SetAPage(int pageno) = 0;
        virtual void SetVPage(int pageno) = 0;

        virtual std::pair<int,int> GetWinSize() = 0;   // x, y
        virtual std::pair<int,int> ReadScreen(int x,int y) = 0; // chr, color
        virtual void SetWinSize(const std::pair<int,int>& newsize, bool approximate) = 0; // x, y

        virtual void OutS(const char* buffer, size_t nbytes) = 0;
        virtual void ScreenPOKE(int x,int y, int colorflag, int value) = 0;

        virtual void ClearEntireScreen() = 0;
        virtual void ClearText(int firstline, int lastline) = 0;

        virtual void SetBorderColor(int) { }

        virtual void ValidateColor(int color) = 0;

        virtual int GetModeNumber() = 0;

        void SetColor(int fg=-1, int bg=-1, int border=-1)
        {
            if(fg != -1) { ValidateColor(fg); fgc=fg; }
            if(bg != -1) { ValidateColor(bg); bgc=bg; }
            if(border != -1) { ValidateColor(border); SetBorderColor(border); }
        }
        int GetBGC() const { return bgc; }
        int GetFGC() const { return fgc; }

        virtual std::string Inkeys(bool wait) = 0; // INKEY$
        virtual int RawInput() = 0;                // INP(&H60)

        /* View print */
    private:
        std::pair<int,int> ViewPrint;
    public:
        const std::pair<int,int>& GetViewPrint() const { return ViewPrint; }
        void ResetViewPrint()
        {
            std::pair<int,int> limits = GetWinSize();
            ViewPrint.first  = 1;
            ViewPrint.second = limits.second;
        }
        void SetViewPrint(int from, int to)
        {
            if(from == -1 && to == -1)
            {
                from = 1;
                to = GetWinSize().second;
            }

            ViewPrint.first = from;
            ViewPrint.second = to;
            std::pair<int,int> pos = GetCursorPos();
            /*
            std::fprintf(stderr, "viewprint(%d,%d); cursor(%d,%d)\n",
                from,to, pos.first,pos.second); fflush(stderr);*/
            if(pos.second < from)      { pos.second = from; SetCursorPos(pos); }
            else if(pos.second >   to) { pos.second = to;   SetCursorPos(pos); }
        }
        void CheckViewPrint(int line)
        {
            if(line < ViewPrint.first || line > ViewPrint.second)
                B_ERROR(5); // illegal function call
        }

        /* CLS */
        void CLS(int type)
        {
    /*
        CLS [-1] Clears either the text or graphics viewport. If a graphics
                 viewport has been set (using VIEW), clears only the graphics
                 viewport. Otherwise, clears the text viewport or entire screen.
        CLS 0    Clears the screen of all text and graphics.
        CLS 1    Clears the graphics viewport or the entire screen if no graphics
                 viewport has been set.
        CLS 2    Clears the text viewport.
    */
            if(type == 0)
            {
                ClearEntireScreen();
                return;
            }
            bool has_gfx_viewport = false;
            if((type < 0 && !has_gfx_viewport) || type == 2)
                ClearText(ViewPrint.first, ViewPrint.second);
            else if((type < 0 && has_gfx_viewport) || type == 1)
                ClearGFXport();
        }

        /* Graphics specific */
    private:
        std::pair<int,int> GFXcursor;
        std::pair<int,int> GFXresolution;
        std::pair<std::pair<double,double>, std::pair<double,double> > GFXwindow;
        std::pair<std::pair<int,int>, std::pair<int,int> > GFXview;
        std::pair<std::pair<double,double>, std::pair<double,double> > GFXtransformation;
        bool VIEWscreen;
        bool WINDOWscreen;
    protected:
        bool GFXwindowSet;
        bool GFXviewSet;
    public:
        const std::pair<int,int>& GetGFXcursor() const { return GFXcursor; }
        const std::pair<std::pair<int,int>, std::pair<int,int> >& GetGFXview() const { return GFXview; }
        const std::pair<int,int>& GetGFXresolution() const { return GFXresolution; }

        double GetAspect()
        {
            // this matches what QB does in CIRCLE
            return (4.0 / 3.0) * GFXresolution.second / GFXresolution.first;
        }

        std::pair<int,int> TranslateCoord(bool step,double x,double y)
        {
            std::pair<int,int> result;
            if(step) { x += GFXcursor.first; y += GFXcursor.second; }

            if(GFXwindowSet || GFXviewSet)
            {
                x = x * GFXtransformation.second.first  + GFXtransformation.first.first;
                y = y * GFXtransformation.second.second + GFXtransformation.first.second;
            }
            return std::pair<int,int> ( (int)(x), (int)(y) );
        }
        void UpdateCoordinateTransformation()
        {
            /*
            Method of transforming coordinates:

            VIEWmode WINDOWmode Transformation

            none     none       No transformation
            none     ACTIVE     Window scaled to resolution upsidedown
            none     SCREEN     Window scaled to resolution
            ACTIVE   none       Coordinates offset by VIEW, no scaling
            ACTIVE   ACTIVE     Window scaled to view limits upsidedown
            ACTIVE   SCREEN     Window scaled to view limits
            SCREEN   none       No transformation
            SCREEN   ACTIVE     Window scaled to resolution upsidedown
            SCREEN   SCREEN     Window scaled to resolution
            */
            int result_x1 = 0, result_y1 = 0;
            int result_x2 = GFXresolution.first, result_y2 = GFXresolution.second;

            double source_x1 = 0, source_y1 = 0;
            double source_x2 = result_x2, source_y2 = result_y2;

            if(GFXviewSet && !VIEWscreen)
            {
                if(GFXwindowSet)
                {
                    result_x1 = GFXview.first.first;
                    result_y1 = GFXview.first.second;
                    result_x2 = GFXview.second.first;
                    result_y2 = GFXview.second.second;
                }
                else
                {
                    result_x1 += GFXview.first.first;
                    result_y1 += GFXview.first.second;
                    result_x2 += GFXview.second.first;
                    result_y2 += GFXview.second.second;
                }
            }

            if(GFXwindowSet)
            {
                source_x1 = GFXwindow.first.first;
                source_y1 = GFXwindow.first.second;
                source_x2 = GFXwindow.second.first;
                source_y2 = GFXwindow.second.second;

                if(WINDOWscreen)
                    std::swap(source_y1, source_y2);
            }

            /*
            Now, user-supplied coordinates are supposed
            to be translated as follows:

            xscale = (result_x2 - result_x1) / (source_x2 - source_x1)
            yscale = (result_y2 - result_y1) / (source_y2 - source_y1)
            x1add  = result_x1 - source_x1 * xscale
            y1add  = result_y1 - source_y1 * xscale

            x = x * xscale + x1add;
            y = y * yscale + y1add;
            */
            GFXtransformation.second.first  = (result_x2 - result_x1) / (source_x2 - source_x1);
            GFXtransformation.second.second = (result_y2 - result_y1) / (source_y2 - source_y1);
            GFXtransformation.first.first  = result_x1 - source_x1 * GFXtransformation.second.first;
            GFXtransformation.first.second = result_y1 - source_y1 * GFXtransformation.second.second;
        }
        void SetGFXwindow(bool screen, double x1,double y1, double x2,double y2)
        {
            FailIfNotGraphicsMode();
            if(x1 == x2 || y1 == y2) B_ERROR(5);
            if(x1 > x2) std::swap(x1,x2);
            if(y1 > y2) std::swap(y1,y2);

            WINDOWscreen = screen;
            GFXwindowSet = true;
            GFXwindow.first.first = x1;
            GFXwindow.first.second = y1;
            GFXwindow.second.first = x2;
            GFXwindow.second.second = y2;
            UpdateCoordinateTransformation();
        }
        void SetGFXview(bool screen, int x1,int y1, int x2,int y2)
        {
            FailIfNotGraphicsMode();
            if(x1 == x2 || y1 == y2) B_ERROR(5);
            if(x1 > x2) std::swap(x1,x2);
            if(y1 > y2) std::swap(y1,y2);

            VIEWscreen = screen;
            GFXviewSet = true;
            GFXview.first.first = x1;
            GFXview.first.second = y1;
            GFXview.second.first = x2;
            GFXview.second.second = y2;
            UpdateCoordinateTransformation();
        }
        void ResetGFXwindow()
        {
            FailIfNotGraphicsMode();
            GFXwindowSet = false;
        }
        void ResetGFXview()
        {
            FailIfNotGraphicsMode();
            VIEWscreen = false;
            GFXviewSet = false;
            GFXview.first  = std::pair<int,int>(1,1);
            GFXview.second = GFXresolution;
        }

        void SetNewResolution(int x,int y)
        {
            GFXresolution.first = x;  GFXcursor.first  = x/2;
            GFXresolution.second = y; GFXcursor.second = y/2;
            ResetGFXwindow();
            ResetGFXview();
        }

        struct DrawInfo;
        void Draw(const std::string& commands);
        void DoDraw(DrawInfo& info, const std::string& commands);

        virtual void FailIfNotGraphicsMode() { B_ERROR(5); }
        virtual void SetPalette(int index, int value) = 0;
        virtual void SetPixel(int x,int y, unsigned color) = 0;
        virtual void Hline(int x1,int x2, int y, unsigned color) = 0;
        virtual void Vline(int y1,int y2, int x, unsigned color) = 0;
        virtual unsigned GetPixel(int x,int y) = 0;

        void Line(int x1,int y1, int x2,int y2, unsigned color, int style=-1);
        void ClippedLine(int x1,int y1, int x2,int y2, unsigned color, int style);

        void FloodFill_Recurse(int x,int y, unsigned color,int edge, unsigned forbid_dirs=0);
        void Paint(const std::string& tile, int edge, int back1=-1, int back2=-1);
        void Paint(unsigned color, int edge);

        virtual void FilledRectangle(int x1,int y1, int x2,int y2, unsigned color)
        {
            ValidateColor(color);
            if(x2 < x1) std::swap(x1, x2);
            if(y2 < y1) std::swap(y1, y2);
            if(x1 < GFXview.first.first) x1 = GFXview.first.first;
            if(x2 > GFXview.second.first) x2 = GFXview.second.first;
            if(y1 < GFXview.first.second) y1 = GFXview.first.second;
            if(y2 > GFXview.second.second) y2 = GFXview.second.second;
            for(int y=y1; y<=y2; ++y)
                Hline(x1,x2, y, color);
        }
        void Rectangle(int x1,int y1, int x2,int y2, unsigned color, int style);

        class CircleRenderer;

        virtual void ClearGFXport()
        {
            FilledRectangle( GFXview.first.first, GFXview.first.second,
                             GFXview.second.first, GFXview.second.second,
                             bgc );
        }
    };

    std::shared_ptr<Screen> CurScreen = nullptr;
    std::map<int, std::shared_ptr<Screen>> OtherScreens;
