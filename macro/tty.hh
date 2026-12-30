#include <unistd.h>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include "macro/error_from_errno.hh"

    #define B_HAS_TERMINAL 1
    bool B_TtyOutput()
    {
        static const bool tty = isatty(STDOUT_FILENO);
        return tty;
    }
    bool B_Interactive()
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
