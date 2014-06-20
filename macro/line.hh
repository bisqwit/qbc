#include "macro/screen_base.hh"

    void ClipUtil(int& b1,int& a1, int oa1,int ob1, int oa2,int ob2, int vb1)
    {
        /* FIXME: the 0.5 here is pretty meaningless considering the int division */
        b1=vb1; a1=(int)(oa1+0.5+(vb1-ob1)*(oa2-oa1)/(ob2-ob1));
    }
    void ClipUtil(int& x1,int& y1,int& x2,int& y2,
                  int vx1,int vy1, int vx2,int vy2,
                  unsigned mode)
    {
        int ox1=x1, oy1=y1, ox2=x2, oy2=y2;
        const unsigned N=1, S=2, W=4, E=8;
        /**/ if(mode&N) {    ClipUtil(y1,x1, ox1,oy1, ox2,oy2, vy1); ContNS:
                       if((mode&(E|W)) && (x1 < vx1 || x1 > vx2))
                         { if(mode & E) goto e; else goto w; } }
        else if(mode&S) {    ClipUtil(y1,x1, ox1,oy1, ox2,oy2, vy2); goto ContNS; }
        else if(mode&W) { w: ClipUtil(x1,y1, oy1,ox1, oy2,ox2, vx1); }
        else if(mode&E) { e: ClipUtil(x1,y1, oy1,ox1, oy2,ox2, vx2); }
    }

    bool ClipLine(int& x1,int& y1, int& x2,int& y2,
                  int vx1,int vy1, int vx2,int vy2)
    {
        const unsigned N=1, S=2, W=4, E=8;
        unsigned C1=0, C2=0;
        if(y1 < vy1) C1 |= N; else if(y1 > vy2) C1 |= S;
        if(x1 < vx1) C1 |= W; else if(x1 > vx2) C1 |= E;
        if(y2 < vy1) C2 |= N; else if(y2 > vy2) C2 |= S;
        if(x2 < vx1) C2 |= W; else if(x2 > vx2) C2 |= E;
        if(!C1 && !C2) return true; // nothing to clip

        ClipUtil(x1,y1, x2,y2, vx1,vy1, vx2,vy2, C1);
        ClipUtil(x2,y2, x1,y1, vx1,vy1, vx2,vy2, C2);

        return x1 >= vx1 && x1 <= vx2  &&  y1 >= vy1 && y1 <= vy2
            && x2 >= vx1 && x2 <= vx2  &&  y2 >= vy1 && y2 <= vy2;
    }

    void Screen::Line(int x1,int y1, int x2,int y2, unsigned color, int style=-1)
    {
        /* Clip line */
        bool still_visible = ClipLine(x1,y1, x2,y2,
            GFXview.first.first,  GFXview.first.second,
            GFXview.second.first, GFXview.second.second);
        if(still_visible)
            ClippedLine(x1,y1, x2,y2, color,style);
    }

    void Screen::ClippedLine(int x1,int y1, int x2,int y2, unsigned color, int style)
    {
        /* Now we don't have to worry about clipping */

        /* Fill the whole int with the style (originally 16-bit) */
        style *= (~0u / 65535u); // 0x000100010001...

        int deltax = abs(x2-x1), deltay = abs(y2-y1);
        bool steep = deltay > deltax;

        if(steep)   { std::swap(x1,y1); std::swap(x2,y2); std::swap(deltax,deltay); }
        if(x1 > x2) { std::swap(x1,x2); std::swap(y1,y2); }

        int error = (deltax + 1) / 2;
        int ystep = y1 < y2 ? 1 : -1;

        if(style == -1)
        {
            /* Optimize as a set of vertical or horizontal lines */
            int x = x1, npixels = (x2-x1)+1;

            void (Screen::*Stripe)(int x1,int x2,int y,unsigned color)
                = steep ? &Screen::Hline : &Screen::Vline;

            // FIXME: Division by zero if deltay==0

            for(int y=y1;;)
            {
                int seq_length = error / deltay;
                if(seq_length >= npixels)
                {
                    (this->*Stripe)(x,x+npixels-1, y, color);
                    break;
                }
                (this->*Stripe)(x,x+seq_length-1, y, color);
                error   -= seq_length * deltay;
                x       += seq_length;
                npixels -= seq_length;
                y       += ystep;
                error   += deltax;
            }
        }
        else
        {
            const unsigned shiftbits = sizeof(style)*8-1;
            const unsigned topmask   = 1U << shiftbits;
            #define LineSetP(x,y) do { \
                if(style & topmask) SetPixel(x, y, color); \
                style = (style << 1) | ((style&topmask) >> shiftbits); \
            } while(0)
            if(steep)
            {
                // y and x are swapped
                for(int x = x1, y = y1; x <= x2; ++x)
                {
                    LineSetP(y,x);
                    error -= deltay;
                    if(error <= 0) { y += ystep; error += deltax; }
                }
            }
            else
            {
                for(int x = x1, y = y1; x <= x2; ++x)
                {
                    LineSetP(x,y);
                    error -= deltay;
                    if(error <= 0) { y += ystep; error += deltax; }
                }
            }
            #undef LineSetP
        }
    }
