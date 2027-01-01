#include <cstdio>
#include <termios.h>
#include <unistd.h>
#include <poll.h>
#include <sys/ioctl.h>
#include <chrono>
#include "macro/screen.hh"

#include <signal.h>
    #define B_HAS_KEY_MODE 1
    // Keep the terminal quiet between polls, including while BASIC is
    // computing the next frame. INPUT switches back to line discipline.
    class QbTerminalMode
    {
        static inline termios original {};
        static inline volatile sig_atomic_t active = 0;
        static constexpr int signals[] = { SIGINT, SIGTERM, SIGHUP, SIGQUIT };
        bool installed[4] = {};

        static void interrupted(int sig)
        {
            if(active) tcsetattr(STDIN_FILENO,TCSANOW,&original);
            // SA_RESETHAND reinstates the original default disposition.
            raise(sig);
        }
    public:
        void enable()
        {
            if(active || !isatty(STDIN_FILENO)) return;
            if(tcgetattr(STDIN_FILENO, &original)) B_ERROR_Errno();
            termios mode = original;
            mode.c_lflag &= ~(ICANON | ECHO | ECHONL);
            mode.c_iflag &= ~IXON; // Ctrl-S and Ctrl-Q can be trapped
            mode.c_cc[VMIN] = 1;
            mode.c_cc[VTIME] = 0;
            struct sigaction action {};
            action.sa_handler = interrupted;
            action.sa_flags = SA_RESETHAND;
            sigemptyset(&action.sa_mask);
            for(unsigned i=0; i<sizeof(signals)/sizeof(*signals); ++i)
            {
                struct sigaction current {};
                installed[i] = sigaction(signals[i],nullptr,&current)==0 &&
                    current.sa_handler==SIG_DFL && sigaction(signals[i],&action,nullptr)==0;
            }
            active = 1;
            if(tcsetattr(STDIN_FILENO, TCSANOW, &mode))
            {
                int error=errno;
                restore();
                errno=error;
                B_ERROR_Errno();
            }
        }
        void restore()
        {
            if(!active) return;
            while(tcsetattr(STDIN_FILENO,TCSANOW,&original)<0 && errno==EINTR) {}
            active = 0;
            for(unsigned i=0; i<sizeof(signals)/sizeof(*signals); ++i)
                if(installed[i])
                {
                    struct sigaction current {};
                    if(!sigaction(signals[i],nullptr,&current) && current.sa_handler==interrupted)
                        signal(signals[i],SIG_DFL);
                }
        }
        ~QbTerminalMode() { restore(); }
    };
    static QbTerminalMode B_KeyMode;

    // Match DOS keyboard flags when the terminal supplies enough information.
    static bool B_MatchTextKey(unsigned char c,unsigned flags=0)
    {
        if(B_KeyHook)
        {
            static const char lower[] = "\0331234567890-=\b\tqwertyuiop[]\r\0asdfghjkl;'\x60\0\\zxcvbnm,./\0*\0 ";
            static const char upper[] = "\033!@#$%^&*()_+\b\tQWERTYUIOP{}\r\0ASDFGHJKL:\"~\0|ZXCVBNM<>?\0*\0 ";
            unsigned char key=c;
            if(c && c<=26 && c!=8 && c!=9 && c!=13) { key='a'+c-1; flags|=4; }
            for(unsigned i=0; key && i<sizeof(lower)-1; ++i)
                if(key==lower[i] || key==upper[i])
                {
                    return B_KeyHook(i+1,flags | (key!=lower[i] ? 3 : 0));
                }
        }
        return false;
    }
    static void B_TextKey(unsigned char c)
    {
        if(!B_MatchTextKey(c)) B_Keys.emplace_back(1,char(c));
    }
    static std::string B_Escape;
    static std::chrono::steady_clock::time_point B_EscapeUntil;
    static void B_FlushEscape()
    {
        for(auto c:B_Escape) B_TextKey(c);
        B_Escape.clear();
    }
    static void B_TerminalByte(char c)
    {
        if(B_Escape.empty())
        {
            if(c != 27) { B_TextKey(c); return; }
            B_EscapeUntil = std::chrono::steady_clock::now() + std::chrono::milliseconds(40);
        }
        else if(B_Escape.size()==1)
        {
            if(c!='[' && c!='O')
            {
                if(c>=32 && B_MatchTextKey(c,8))
                {
                    B_Escape.clear();
                    return;
                }
                B_FlushEscape(); B_TerminalByte(c); return;
            }
        }
        else if(B_Escape.size()>=12 || !((c>='0' && c<='9') || c==';'))
        {
            unsigned scan=0, flags=0;
            auto param=std::strtoul(B_Escape.c_str()+2,nullptr,10);
            auto semi=B_Escape.find(';');
            if(semi!=std::string::npos)
            {
                auto mod=std::strtoul(B_Escape.c_str()+semi+1,nullptr,10);
                if(mod>=2 && mod<=8)
                {
                    --mod;
                    flags=((mod&1)?3:0)|((mod&2)?8:0)|((mod&4)?4:0);
                }
            }
            if(c>='A' && c<='D') scan="HPMK"[c-'A'];
            if(c>='P' && c<='S') scan=59+c-'P';
            if(c=='H') scan=71;
            if(c=='F') scan=79;
            if(c=='~')
            {
                static constexpr unsigned codes[]={0,71,82,83,79,73,81,71,79,0,0,
                                                  59,60,61,62,63,0,64,65,66,67,68,0,87,88};
                if(param<sizeof(codes)/sizeof(*codes)) scan=codes[param];
            }
            if(scan)
            {
                B_Escape.clear();
                if(scan>=71 && scan<=83) flags|=128;
                if(!B_KeyHook || !B_KeyHook(scan,flags))
                    B_ExtendedKey(scan>=87 ? scan+46 : scan);
                return;
            }
            B_FlushEscape();
            B_TerminalByte(c);
            return;
        }
        B_Escape += c;
    }

    static void B_PollTrapKeys()
    {
        // Leave redirected input to INPUT, INPUT$ and INKEY$.
        if(!B_KeyActive || !isatty(STDIN_FILENO)) return;
        if(!B_Escape.empty() && std::chrono::steady_clock::now()>=B_EscapeUntil)
            B_FlushEscape();
        pollfd fd{STDIN_FILENO,POLLIN,0};
        for(unsigned n=0; n<64 && poll(&fd,1,0)>0 && (fd.revents&POLLIN); ++n)
        {
            unsigned char c;
            if(read(fd.fd,&c,1)!=1) break;
            B_TerminalByte(c=='\n' ? '\r' : c==127 ? '\b' : c);
        }
    }

    // SLEEP tests readiness without consuming the key. Keep pumping SDL
    // while waiting, including when there is no terminal attached.
    bool B_KeyReady(int timeout,bool sleeping=false,std::size_t buffered=0)
    {
        B_ServiceUI(true);
        if(!B_Escape.empty() && std::chrono::steady_clock::now() >= B_EscapeUntil)
            B_FlushEscape();
        if(B_Keys.size()>buffered) return true;
        pollfd fd{STDIN_FILENO, POLLIN, 0};
        if(B_VideoPump && !isatty(fd.fd)) fd.fd = -1;
        int n = poll(&fd,1,timeout);
        if(n < 0 && errno != EINTR) B_ERROR_Errno();
        if(n > 0 && (fd.revents & POLLIN))
        {
            if(!sleeping) return true;
            if(isatty(fd.fd))
            {
                if(!B_KeyActive) return true;
                B_PollTrapKeys();
                return B_Keys.size()>buffered;
            }
            // poll can also report readable at EOF, e.g. /dev/null.
            int bytes=0;
            if(ioctl(fd.fd,FIONREAD,&bytes)==0 && bytes>0) return true;
        }
        if(n > 0 && timeout > 0) poll(nullptr,0,timeout);
        return false;
    }

    std::string Screen::Inkeys(bool wait)
    {
        B_KeyMode.enable();
        do
        {
            if(!B_KeyReady(wait ? 10 : 0)) { if(wait) continue; return {}; }
            if(!B_Keys.empty())
            {
                auto key = std::move(B_Keys.front());
                B_Keys.pop_front();
                return key;
            }
            unsigned char c;
            auto n = read(STDIN_FILENO,&c,1);
            if(n < 0 && errno == EINTR) continue;
            if(n < 0) B_ERROR_Errno();
            if(n == 0) break;
            char byte = char(c == '\n' ? '\r' : c == 127 ? '\b' : c);
            if(!isatty(STDIN_FILENO)) return std::string(1,byte);
            B_TerminalByte(byte);
        } while(wait || !B_Keys.empty() || !B_Escape.empty());
        return {};
    }
