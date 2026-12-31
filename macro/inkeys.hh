#include <cstdio>
#include <termios.h>
#include <unistd.h>
#include <poll.h>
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

    // A terminal can split a CSI or SS3 arrow over several polls. Only a
    // complete sequence is an extended key. Preserve unrelated input.
    static std::string B_Escape;
    static std::chrono::steady_clock::time_point B_EscapeUntil;
    static void B_FlushEscape()
    {
        for(char c: B_Escape) B_Keys.emplace_back(1,c);
        B_Escape.clear();
    }
    static void B_TerminalByte(char c)
    {
        if(B_Escape.empty())
        {
            if(c != 27) { B_Keys.emplace_back(1,c); return; }
            B_EscapeUntil = std::chrono::steady_clock::now() + std::chrono::milliseconds(40);
        }
        else if(B_Escape.size()==1)
        {
            if(c!='[' && c!='O') { B_FlushEscape(); B_TerminalByte(c); return; }
        }
        else if(c>='A' && c<='D')
        {
            std::string key(2, '\0');
            key[1] = "HPMK"[c-'A'];
            B_Keys.push_back(key);
            B_Escape.clear();
            return;
        }
        else if(B_Escape.size() >= 12 || !((c>='0' && c<='9') || c==';'))
        {
            B_FlushEscape();
            B_TerminalByte(c);
            return;
        }
        B_Escape += c;
    }

    // SLEEP tests readiness without consuming the key. Keep pumping SDL
    // while waiting, including when there is no terminal attached.
    bool B_KeyReady(int timeout)
    {
        B_ServiceUI(true);
        if(!B_Escape.empty() && std::chrono::steady_clock::now() >= B_EscapeUntil)
            B_FlushEscape();
        if(!B_Keys.empty()) return true;
        pollfd fd{STDIN_FILENO, POLLIN, 0};
        if(B_VideoPump && !isatty(fd.fd)) fd.fd = -1;
        int n = poll(&fd,1,timeout);
        if(n < 0 && errno != EINTR) B_ERROR_Errno();
        if(n > 0 && (fd.revents & POLLIN)) return true;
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
