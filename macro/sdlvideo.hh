#include <SDL.h>
#include <atomic>
#include "macro/console_input_graphics.hh"
#include "macro/screen_graphics.hh"

    // Only the flag crosses threads. SDL event handling, drawing and all
    // BASIC state stay on the main thread. Multiple requests can coalesce.
    static std::atomic<bool> B_VideoDue{false};
    static Uint32 SDLCALL B_RequestVideo(Uint32 interval, void*)
    {
        B_VideoDue.store(true, std::memory_order_relaxed);
        return interval;
    }

    struct QBVideo
    {
        SDL_Window* window=nullptr;
        static constexpr Uint32 interval=12;
        SDL_TimerID timer=0;
        Uint32 last=0;
        bool manual=false, suppress_text=false;
        ~QBVideo()
        {
            if(!window) return;
            if(timer)
            {
                SDL_RemoveTimer(timer);
                SDL_QuitSubSystem(SDL_INIT_TIMER);
            }
            SDL_StopTextInput();
            SDL_DestroyWindow(window);
            SDL_QuitSubSystem(SDL_INIT_VIDEO);
        }
        // Fit a centered logical framebuffer inside the current drawable.
        static SDL_Rect viewport(int w,int h,int dw,int dh)
        {
            int width=dw, height=dh;
            if(1LL*dw*h > 1LL*dh*w) width=std::max(1,int(1LL*dh*w/h));
            else height=std::max(1,int(1LL*dw*h/w));
            return {(dw-width)/2,(dh-height)/2,width,height};
        }
        static int initialScale(int w,int h,int dw,int dh)
        {
            return std::max(1,std::min(dw*2/3/w,dh*2/3/h));
        }
        void open(int w,int h)
        {
            // Preserve a user resize and maximize state across SCREEN changes.
            if(window) return;
            if(SDL_InitSubSystem(SDL_INIT_VIDEO)<0) B_ERROR(68);
            SDL_Rect bounds{};
            int scale=1;
            if(SDL_GetDisplayUsableBounds(0,&bounds)==0)
                scale=initialScale(w,h,bounds.w,bounds.h);
            window=SDL_CreateWindow("QBC",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
                                    w*scale,h*scale,SDL_WINDOW_RESIZABLE);
            if(!window) { SDL_QuitSubSystem(SDL_INIT_VIDEO); B_ERROR(68); }
            SDL_StartTextInput();
            if(SDL_InitSubSystem(SDL_INIT_TIMER)==0)
            {
                timer=SDL_AddTimer(interval, B_RequestVideo, nullptr);
                if(!timer) SDL_QuitSubSystem(SDL_INIT_TIMER);
            }
            // Fall back to the clock check if timers are unavailable.
            if(!timer) B_VideoDue.store(true, std::memory_order_relaxed);
        }
        void pump(bool pollNow, bool present=false)
        {
            // INKEY$ and INP must see new events immediately, even when
            // called after every scanline. Only throttle automatic redraws.
            const Uint32 now=SDL_GetTicks();
            const bool due=now-last>=interval;
            if(!pollNow && !present && !due) return;
            Screen& s=*CurScreen;
            bool repaint=false;
            SDL_Event e;
            while(SDL_PollEvent(&e))
            {
                if(e.type==SDL_QUIT) std::exit(0);
                if(e.type==SDL_WINDOWEVENT)
                    switch(e.window.event)
                    {
                        case SDL_WINDOWEVENT_EXPOSED:
                        case SDL_WINDOWEVENT_SIZE_CHANGED:
                        case SDL_WINDOWEVENT_RESIZED:
                        case SDL_WINDOWEVENT_RESTORED:
                            repaint=true;
                    }
                if(e.type==SDL_TEXTINPUT)
                {
                    if(suppress_text) { suppress_text=false; continue; }
                    for(const char* p=e.text.text; *p; ++p)
                        if((unsigned char)*p<128) B_Keys.emplace_back(1,*p);
                }
                if(e.type!=SDL_KEYDOWN && e.type!=SDL_KEYUP) continue;
                unsigned scan=B_ScanEvent(e.key);
                suppress_text=false;
                if(e.type!=SDL_KEYDOWN) continue;
                auto mod=e.key.keysym.mod;
                unsigned flags = ((mod & KMOD_SHIFT) ? 3 : 0)
                               | ((mod & KMOD_CTRL) ? 4 : 0)
                               | ((mod & KMOD_ALT) ? 8 : 0)
                               | ((mod & KMOD_NUM) ? 32 : 0)
                               | ((mod & KMOD_CAPS) ? 64 : 0)
                               | ((scan & 256) ? 128 : 0);
                if(scan && B_KeyHook && B_KeyHook(scan & 255,flags))
                {
                    // SDL normally delivers text for this key in a second event.
                    auto sym=e.key.keysym.sym;
                    suppress_text=(sym>=32 && sym<=126) || (sym>=SDLK_KP_1 && sym<=SDLK_KP_PERIOD);
                    continue;
                }
                if(scan>=59 && scan<=68) { B_ExtendedKey(scan); continue; }
                if(scan==87 || scan==88) { B_ExtendedKey(scan+46); continue; }
                if(!(e.key.keysym.mod & KMOD_NUM))
                {
                    switch(e.key.keysym.sym)
                    {
                        case SDLK_KP_8: B_Keys.emplace_back("\0H",2); continue;
                        case SDLK_KP_2: B_Keys.emplace_back("\0P",2); continue;
                        case SDLK_KP_4: B_Keys.emplace_back("\0K",2); continue;
                        case SDLK_KP_6: B_Keys.emplace_back("\0M",2); continue;
                    }
                }
                switch(e.key.keysym.sym)
                {
                    case SDLK_UP:    B_Keys.emplace_back("\0H",2); break;
                    case SDLK_DOWN:  B_Keys.emplace_back("\0P",2); break;
                    case SDLK_LEFT:  B_Keys.emplace_back("\0K",2); break;
                    case SDLK_RIGHT: B_Keys.emplace_back("\0M",2); break;
                    case SDLK_HOME: case SDLK_END: case SDLK_PAGEUP:
                    case SDLK_PAGEDOWN: case SDLK_INSERT: case SDLK_DELETE:
                        B_ExtendedKey(scan & 255); break;
                    case SDLK_ESCAPE: B_Keys.emplace_back(1,27); break;
                    case SDLK_TAB: B_Keys.emplace_back(1,9); break;
                    case SDLK_RETURN: case SDLK_KP_ENTER: B_Keys.emplace_back(1,13); break;
                    case SDLK_BACKSPACE: B_Keys.emplace_back(1,8); break;
                }
            }
            // Early input polls must neither present nor postpone a dirty frame.
            if(!due && !present && !repaint) return;
            last=now;
            bool update = (s.dirty && !manual) || present;
            if((!repaint && !update) || (SDL_GetWindowFlags(window)&SDL_WINDOW_MINIMIZED)) return;
            SDL_Surface* dest=SDL_GetWindowSurface(window);
            if(!dest) B_ERROR(68);
            if(dest->w<=0 || dest->h<=0) return;
            auto [w,h]=s.GraphicsDimensions;
            auto& src=s.pages[s.visible_page].GraphicsBuffer;
            // While in manual mode a window resize must redraw only the
            // last presented frame, even when the next one is dirty.
            if(update || frame.size()!=std::size_t(w)*h)
            {
                frame.resize(std::size_t(w)*h);
                for(int y=0;y<h;++y)
                    for(int x=0;x<w;++x)
                    {
                        auto pixel=src[(y+s.border)*s.stride+x+s.border];
                        frame[y*w+x]=s.Palette.empty() ? pixel : s.Palette[pixel];
                    }
                s.dirty=false;
            }
            SDL_Rect area=viewport(w,h,dest->w,dest->h);
            // The window surface can be replaced by SDL on every resize.
            // Never copy an unscaled logical frame into a smaller surface.
            auto* source=SDL_CreateRGBSurfaceWithFormatFrom(frame.data(),w,h,32,w*4,SDL_PIXELFORMAT_RGB888);
            if(!source) B_ERROR(68);
            bool failed = ((area.w!=dest->w || area.h!=dest->h) && SDL_FillRect(dest,nullptr,0)<0)
                       || SDL_BlitScaled(source,nullptr,dest,&area)<0;
            SDL_FreeSurface(source);
            if(failed || SDL_UpdateWindowSurface(window)<0) B_ERROR(68);
        }
        std::vector<Uint32> frame;
    };
    static QBVideo B_Video;
    inline void B_UI_TICK()
    {
        if(B_VideoDue.load(std::memory_order_relaxed)) [[unlikely]]
        {
            if(B_Video.timer) B_VideoDue.store(false, std::memory_order_relaxed);
            B_ServiceUI(B_Video.timer != 0);
        }
    }
    #define B_HAS_VIDEO_TICK 1
