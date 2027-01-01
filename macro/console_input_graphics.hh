#include <SDL.h>
#include "macro/ui_service.hh"

    // Feed the emulated keyboard controller from the existing SDL event pump.
    // INKEY$ receives logical keys separately, never key-up events.
    static unsigned B_ScanEvent(const SDL_KeyboardEvent& event)
    {
        unsigned scancode = event.type == SDL_KEYUP ? 0x80 : 0;
        #define key(sdlk, code) \
            case SDLK_##sdlk: \
                scancode |= (code); \
                break;
        switch(event.keysym.sym)
        {
            key(ESCAPE, 1)
            key(1,2) key(2,3) key(3,4) key(4,5) key(5,6) key(6,7) key(7,8) key(8,9) key(9,10) key(0,11)
            key(MINUS,12) key(EQUALS,13)
            key(BACKSPACE,14) key(TAB,15)
            key(q,16) key(w,17) key(e,18) key(r,19) key(t,20) key(y,21) key(u,22) key(i,23) key(o,24) key(p,25)
            key(LEFTBRACKET,26) key(RIGHTBRACKET,27)
            key(RETURN,28) key(LCTRL,29)
            key(a,30) key(s,31) key(d,32) key(f,33) key(g,34) key(h,35) key(j,36) key(k,37) key(l,38)
            key(SEMICOLON,39) key(QUOTE,40) key(BACKQUOTE,41)
            key(LSHIFT,42) key(BACKSLASH,43)
            key(z,44) key(x,45) key(c,46) key(v,47) key(b,48) key(n,49) key(m,50)
            key(COMMA,51) key(PERIOD,52) key(SLASH,53)
            key(RSHIFT,54)
            key(KP_MULTIPLY,55)
            key(LALT,56) key(SPACE,57) key(CAPSLOCK,58)
            key(F1,59) key(F2,60) key(F3,61) key(F4,62) key(F5,63) key(F6,64) key(F7,65) key(F8,66) key(F9,67) key(F10,68)
            key(NUMLOCKCLEAR,69) key(SCROLLLOCK,70)
            key(KP_7,71) key(KP_8,72) key(KP_9,73) key(KP_MINUS,74)
            key(KP_4,75) key(KP_5,76) key(KP_6,77) key(KP_PLUS,78)
            key(KP_1,79) key(KP_2,80) key(KP_3,81) key(KP_0,82) key(KP_PERIOD,83)
            key(LESS,86) key(F11,87) key(F12,88)
            key(KP_ENTER,28+256) key(RCTRL, 29+256) key(KP_DIVIDE, 53+256)
            key(PRINTSCREEN,55+256) key(RALT,56+256)

            key(UP,72+256) key(DOWN,80+256) key(LEFT,75+256) key(RIGHT,77+256)
            key(HOME,71+256) key(END,79+256)
            key(PAGEUP,73+256) key(PAGEDOWN,81+256) key(INSERT,82+256) key(DELETE,83+256)

            case SDLK_PAUSE:
                if(event.type == SDL_KEYDOWN)
                    for(unsigned c: {0xe1,0x1d,0x45,0xe1,0x9d,0xc5}) B_PushScan(c);
                return 0;
            default: return 0;
        }
        #undef key
        if(scancode & 256) B_PushScan(0xe0);
        B_PushScan(scancode & 255);
        return scancode;
    }
