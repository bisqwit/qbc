#include "macro/inputstreambase.hh"
#include "macro/inkeys.hh"

    class StandardInput final: public InputStreamBase
    {
        std::string buffer;
        std::size_t offset=0;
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
        int InputChar() override
        {
            if(offset==buffer.size()) { GotEOL=true; return -1; }
            return static_cast<unsigned char>(buffer[offset++]);
        }
        void GotOverflow() override
        {
            if(!isatty(0)) B_ERROR(6);
            InputError=true;
        }
    public:
        void BeginInput() override
        {
            InputError=GotEOL=false;
            offset=0;
            ReadLine(buffer);
        }
        void ReadLine(std::string& line) override
        {
            line.clear();
            if(B_Interactive() && B_VideoPump)
            {
                for(;;)
                {
                    auto key=CurScreen->Inkeys(true);
                    if(key=="\r") { CurScreen->OutS("\n",1); return; }
                    if(key=="\b" && !line.empty()) { line.pop_back(); CurScreen->OutS("\b \b",3); }
                    if(key.size()==1 && (unsigned char)key[0]>=32)
                    { line+=key; CurScreen->OutS(key.data(),1); }
                }
            }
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
        std::string Input_N(std::size_t n) override
        {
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
    InputStreamBase& GET_STDIN() { static StandardInput in; return in; }
