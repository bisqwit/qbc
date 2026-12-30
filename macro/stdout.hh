#include "macro/printstreambase.hh"
#include "macro/screen.hh"

    class StandardOutput final: public PrintStreamBase
    {
        unsigned column=0, width=0;
    public:
        unsigned GetXpos() const override
        {
            return B_TtyOutput() ? CurScreen->GetCursorPos().first-1 : column;
        }
        unsigned GetXsize() const override
        {
            return B_TtyOutput() ? CurScreen->TextDimensions.first : width;
        }
        unsigned GetZoneWidth() const override { return GetXsize() ? GetXsize() : 80; }
        void SetXsize(unsigned n) override { width=n; }
        void DoCRLF() override { Write("\n",1); }
        void Write(const void* data, std::size_t n) override
        {
            const char* bytes=static_cast<const char*>(data);
            if(B_TtyOutput()) { CurScreen->OutS(bytes,n); return; }
            B_Write(bytes,n);
            for(std::size_t i=0;i<n;++i)
                column=(bytes[i]=='\n' || bytes[i]=='\r') ? 0 : column+1;
        }
    };
    PrintStreamBase& GET_STDOUT() { static StandardOutput out; return out; }
