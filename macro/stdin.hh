#include "macro/inputstreambase.hh"
#include "macro/inkeys.hh"

#include "macro/stdout.hh"
#include "macro/print_methods.hh"

    class StandardInput
    {
        int readByte()
        {
            for(;;)
            {
                B_ServiceUI(true);
                if(B_VideoPump)
                {
                    pollfd fd{0,POLLIN,0};
                    int n=poll(&fd,1,10);
                    if(!n || (n<0 && errno==EINTR)) continue;
                    if(n<0) B_ERROR_Errno();
                }
                unsigned char c;
                auto n=read(0,&c,1);
                if(n>=0) return n ? int(c) : -1;
                if(errno!=EINTR) B_ERROR_Errno();
            }
        }
    public:
        void ReadLine(std::string& line, bool newline)
        {
            line.clear();
            if((B_Interactive() && (B_VideoPump || !newline))
               || (isatty(0) && (B_KeyActive || B_HasMacros || !B_Keys.empty())))
            {
                for(;;)
                {
                    auto key=CurScreen->Inkeys(true);
                    if(key.empty() || key=="\004") B_ERROR(62);
                    if(key=="\r") { if(newline) CurScreen->OutS("\n",1); return; }
                    if(key=="\b" && !line.empty()) { line.pop_back(); CurScreen->OutS("\b \b",3); }
                    if(key.size()==1 && ((unsigned char)key[0]>=32 || key=="\t"))
                    { line+=key; CurScreen->OutS(key.data(),1); }
                }
            }
            B_KeyMode.restore();
            for(;;)
            {
                int c=readByte();
                if(c<0 && line.empty()) B_ERROR(62);
                if(c<0 || c=='\n')
                {
                    if(c=='\n' && !line.empty() && line.back()=='\r') line.pop_back();
                    if(B_Interactive())
                    {
                        // Canonical input was already echoed by the terminal.
                        CurScreen->OutS(line.data(),line.size(),false);
                        CurScreen->OutS("\n",1,false);
                    }
                    return;
                }
                line+=char(c);
            }
        }
        std::string Input_N(std::size_t n)
        {
            if(n>32767) B_ERROR(5);
            std::string s;
            while(s.size()<n)
            {
                if(isatty(0))
                {
                    auto key=CurScreen->Inkeys(true);
                    if(key.size()==1) s+=key;
                    continue;
                }
                int c=readByte();
                if(c<0) B_ERROR(62);
                s+=char(c);
            }
            return s;
        }
    };
    StandardInput& GET_STDIN() { static StandardInput in; return in; }

    template<B_WritableString String>
    void B_ReadResponse(String& target, bool newline)
    {
        std::string line;
        GET_STDIN().ReadLine(line,newline);
        // Echo redirected input once, before parsing or truncating it.
        if(!isatty(STDIN_FILENO))
        {
            auto& out = GET_STDOUT();
            out.Write(line);
            if(newline) out.DoCRLF();
        }
        target = std::move(line);
    }

    class QbInputRecord: public InputStreamBase
    {
        const std::string& line;
        std::size_t pos = 0;
        int Next() override { return pos == line.size() ? -1 : (unsigned char)line[pos++]; }
        void PutBack(int) override { --pos; }
    public:
        explicit QbInputRecord(const std::string& s) : InputStreamBase(false), line(s) {}
    };
