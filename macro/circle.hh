#include "macro/screen_line.hh"
#include <optional>

    class Screen::CircleRenderer
    {
        bool scaling_x;
        int integ_aspect;    // aspectr
        unsigned num_points; // cnpnts

        int centerline_from_start; //0=no need, 1=will need, 2=done
        int centerline_from_end;   // -"-
        int centerx, centery;

        bool angles_specified;
        bool plot_when_between; // cplotf
        int startcount; // cstcnt
        int endcount;   // cencnt

        int radius;

        Screen* scrn;
    public:
        CircleRenderer(int cx,int cy, int rad, Screen* s)
            : scaling_x(false),
              integ_aspect(256.0),
              num_points( (int)(0.5 + rad * (sqrt(2) / 2.0)) ),
              centerline_from_start(0),
              centerline_from_end(0),
              centerx(cx), centery(cy),
              angles_specified(false),
              plot_when_between(false), startcount(0), endcount(0),
              radius(rad),
              scrn(s)
        {
            SetAspect(4.f * s->GraphicsDimensions.second / (3.f * s->GraphicsDimensions.first));
        }

        void SetBeginAngle(float start)
        {
            angles_specified = true;
            endcount = 65535; // infinite end count
            startcount = AngleCalc(start, centerline_from_start);
            plot_when_between = true; // polarity counterclockwise
        }
        void SetEndAngle(float end)
        {
            angles_specified = true;
            endcount = AngleCalc(end, centerline_from_end);
            plot_when_between = true; // polarity counterclockwise
        }
        void SetAspect(float aspect)
        {
            if(!std::isfinite(aspect)) B_ERROR(5);
            scaling_x = aspect <= 1.f;
            // CIRCLE.ASM, B$CASP (also GW-BASIC ADVGRP.ASM): round
            // aspect*256 to a signed 32-bit integer, then keep the low
            // byte of AX. A nonzero AH with AL=0 means unity.
            // Thus -1.57 becomes -402, whose low byte is 110 (0.4296875).
            const double scaled=std::nearbyint(256.0 * (scaling_x ? aspect : 1.0/aspect));
            if(scaled < -2147483648.0) B_ERROR(6);
            const unsigned word=unsigned(int(scaled)) & 0xFFFF;
            integ_aspect=word & 255;
            if(!integ_aspect && word) integ_aspect=256;
        }
        void Render(unsigned color)
        {
            if(radius < 0) B_ERROR(5);
            scrn->VerifyColor(color);

            // if window scaling is used, radius will be scaled by X coordinate
            //   i.e. multiplied by viewwidth / windowwidth

            // If aspect = 1:
            //   width=radius
            //  height=radius

            // If aspect <= 0, the effective scale is the fixed-point
            // fraction described in SetAspect (zero is a horizontal line).

            // If aspect < 1
            //   width=radius
            //  height=radius * aspect

            // If aspect > 1
            //   width=radius / aspect
            //  height=radius

            if(startcount >= endcount)
            {
                std::swap(startcount, endcount);
                std::swap(centerline_from_start, centerline_from_end);
                plot_when_between = false; // polarity clockwise?
            }
            if(startcount == endcount
            && (centerline_from_start || centerline_from_end))
                centerline_from_start = centerline_from_end = 1; // set both checks

            int x = radius, y = 0, sum = 1 - radius;
            for(; y<=x; ++y)
            {
                CirclePlot8(x,y, color);
                if(sum >= 0) { sum += 2*(y-x) + 5; --x; }
                else        { sum += 2*y + 3; }
            }
        }
    private:
        bool CenterLine(int pointx,int pointy, int& flag, unsigned color) const
        {
            if(flag == 0) return true; // normal point
            if(flag == 2) return false; // already plotted
            flag = 2;
            B_DrawLine(centerx, centery, pointx,pointy, color);
            return false; // don't need to plot anymore
        }

        void CirclePlot4(unsigned octantpointcount,
                         unsigned circlepointcount,
                         int x_1, int y_1, int x_2, int y_2,
                         unsigned color)
        {
            for(unsigned a=4; ; )
            {
                int pointx = x_1 + centerx;
                int pointy = y_1 + centery;

                bool do_plot = true;

                if(angles_specified)
                {
                    int bx = circlepointcount;
                    circlepointcount = num_points * 2 + bx;
                    bx += octantpointcount;

                    if(bx == startcount) // at starting point?
                    {
                        // line at starting point
                        do_plot = CenterLine(pointx,pointy, centerline_from_start, color);
                    }
                    else if(bx == endcount) // at end point?
                    {
                        // line at ending point
                        do_plot = CenterLine(pointx,pointy, centerline_from_end, color);
                    }
                    else
                        do_plot = (bx >= startcount && bx < endcount)
                                ? plot_when_between
                                : !plot_when_between;
                }
                if(do_plot)
                {
                    scrn->SetPixel(pointx,pointy, color);
                }
                if(--a == 0) break;

                std::swap(x_1,y_2); x_1=-x_1;
                std::swap(y_1,x_2); y_1=-y_1;
            }
        }
        void CirclePlot8(int x,int y, unsigned color)
        {
            unsigned octantpointcount = y; // cpcnt
            unsigned circlepointcount = 0; // cpcnt8

            int y_scaled = (y * integ_aspect + 128) >> 8;
            int x_scaled = (x * integ_aspect + 128) >> 8;

            if(scaling_x)
                { std::swap(x, x_scaled);
                  std::swap(y, y_scaled); }

            int x_1 = x_scaled, y_1 = y; // dx>si,    di>di
            int y_2 = y_scaled, x_2 = x; // bx>cxoff, si>cyoff

            CirclePlot4(octantpointcount,
                        circlepointcount,
                        x_1, -y_1,  x_2, y_2, color); // (x,-sy), (-y,-sx), (-x,sy), (y,-sx)
             /*
                      0    1    2    3
              x_1:   x_1 -y_2 -x_1  y_2
              y_1:  -y_1 -x_2  y_1  x_2
              x_2:   x_2 -y_1 -x_2  y_1
              y_2:   y_2  x_1 -y_2 -x_1
             */

            circlepointcount = num_points;
            octantpointcount = circlepointcount - octantpointcount;

            CirclePlot4(octantpointcount,
                        circlepointcount,
                        y_2, -x_2, y_1,  x_1, color); // (y,-sx), (-x,-sx), (-y,sx), (x,sy)
             /*
                      0    1    2    3
              x_1:   y_2 -x_1  -y_2  x_1
              y_1:  -x_2 -y_1   x_2  y_1
              x_2:   y_1 -x_2  -y_1  x_2
              y_2:   x_1  y_2  -x_1 -y_2
             */
        }

        int AngleCalc(float angle, int& centerline)
        {
            const float pi    = 3.141592653f;
            const float pi2   = 2*pi;
            const float pirp4 = 4/pi;

            if(angle < 0) { centerline=1; angle=-angle; }
            if(!std::isfinite(angle) || angle > pi2) B_ERROR(5);

            // CirclePlot8 counts y forward from the nearest cardinal
            // axis in even octants, and backwards in odd octants.
            int octant = int(angle * pirp4);
            int axis = (octant+1) & ~1;
            float offset = (axis & 2) ? std::cos(angle) : std::sin(angle);
            int count = std::lround(radius * std::fabs(offset));
            return axis * int(num_points) + ((octant & 1) ? -count : count);
        }
    };

    template<typename T1, typename T2>
    void B_CIRCLE(bool step, T1 x, T2 y, float radius,
                  std::optional<int> color={}, std::optional<float> start={},
                  std::optional<float> end={}, std::optional<float> aspect={})
    {
        B_ErrorContext context([&](char* out, std::size_t n) {
            char c[32], a[32], b[32], s[32];
            if(color) std::snprintf(c,sizeof c,"%d",*color);
            if(start) std::snprintf(a,sizeof a,"%.9g",*start);
            if(end) std::snprintf(b,sizeof b,"%.9g",*end);
            if(aspect) std::snprintf(s,sizeof s,"%.9g",*aspect);
            std::snprintf(out,n,"CIRCLE%s (%.9g, %.9g), radius=%.9g, color=%s, start=%s, end=%s, aspect=%s",
                          step ? " STEP" : "",double(x),double(y),radius,
                          color ? c : "<omitted>", start ? a : "<omitted>",
                          end ? b : "<omitted>", aspect ? s : "<omitted>");
        });
        auto coord=CurScreen->TranslateCoord(step,x,y);
        if(!(radius >= 0 && radius <= 32767)) B_ERROR(5);
        int scaled_radius = std::lround(radius);
        Screen::CircleRenderer r(coord.first,coord.second, scaled_radius, &*CurScreen);
        if(start) r.SetBeginAngle(*start);
        if(end) r.SetEndAngle(*end);
        if(aspect) r.SetAspect(*aspect);
        int attr=color.value_or(-1);
        if(attr==-1) attr=CurScreen->GetForegroundColor();
        r.Render(attr);
    }
