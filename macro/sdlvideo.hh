#include <SDL.h>
#include "macro/console_input_graphics.hh"
#include "macro/screen_graphics.hh"

    // Called only on the BASIC program's thread.
    struct QBVideo
    {
        SDL_Window* window=nullptr;
        Uint32 last=0;
        ~QBVideo()
        {
            if(!window) return;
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
        }
        void pump(bool force)
        {
            Uint32 now=SDL_GetTicks();
            if(!force && now-last<12) return;
            last=now;
            Screen& s=*CurScreen;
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
                            s.dirty=true;
                    }
                if(e.type==SDL_TEXTINPUT)
                {
                    for(const char* p=e.text.text; *p; ++p)
                        if((unsigned char)*p<128) B_Keys.emplace_back(1,*p);
                }
                if(e.type==SDL_KEYDOWN || e.type==SDL_KEYUP) B_ScanEvent(e.key);
                if(e.type!=SDL_KEYDOWN) continue;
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
                    /* FIXME: Add home,end,pagedown,pageup, F1..F12, alt+same, shift+same */
                    case SDLK_ESCAPE: B_Keys.emplace_back(1,27); break;
                    case SDLK_TAB: B_Keys.emplace_back(1,9); break;
                    case SDLK_RETURN: case SDLK_KP_ENTER: B_Keys.emplace_back(1,13); break;
                    case SDLK_BACKSPACE: B_Keys.emplace_back(1,8); break;
                }
            }
            if(!s.dirty || (SDL_GetWindowFlags(window)&SDL_WINDOW_MINIMIZED)) return;
            SDL_Surface* dest=SDL_GetWindowSurface(window);
            if(!dest) B_ERROR(68);
            if(dest->w<=0 || dest->h<=0) return;
            auto [w,h]=s.GraphicsDimensions;
            auto& src=s.pages[s.visible_page].GraphicsBuffer;
            frame.resize(w*h);
            for(int y=0;y<h;++y)
                for(int x=0;x<w;++x)
                    frame[y*w+x]=s.Palette[src[(y+s.border)*s.stride+x+s.border]];
            SDL_Rect area=viewport(w,h,dest->w,dest->h);
            // The window surface can be replaced by SDL on every resize.
            // Never copy an unscaled logical frame into a smaller surface.
            auto* source=SDL_CreateRGBSurfaceWithFormatFrom(frame.data(),w,h,32,w*4,SDL_PIXELFORMAT_RGB888);
            if(!source) B_ERROR(68);
            bool failed = ((area.w!=dest->w || area.h!=dest->h) && SDL_FillRect(dest,nullptr,0)<0)
                       || SDL_BlitScaled(source,nullptr,dest,&area)<0;
            SDL_FreeSurface(source);
            if(failed || SDL_UpdateWindowSurface(window)<0) B_ERROR(68);
            s.dirty=false;
        }
        std::vector<Uint32> frame;
    };
    static QBVideo B_Video;
    #define B_UI_TICK() B_ServiceUI()
