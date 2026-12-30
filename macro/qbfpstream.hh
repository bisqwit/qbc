#include <vector>
#include <cstdio>

#include "macro/printstreambase.hh"
#include "macro/error_from_errno.hh"

    /* File writing */
    class QbFPstream: public PrintStreamBase
    {
    public:
        FILE* fp;
        unsigned width;
        unsigned column=0;
        std::vector<char> buffer;
    public:
        QbFPstream(int fd, unsigned reclen=0) : fp(fd < 0 ? nullptr : fdopen(fd, "w")), width(0)
        {
            if(fd < 0) return;
            if(!fp) std::perror("fdopen(\"w\"\051"); // \051 codes for ')'
            else if(reclen) { buffer.resize(reclen); std::setvbuf(fp, &buffer[0], _IOFBF, reclen); }
        }

        virtual unsigned GetXpos() const
        {
            return column;
        }
        virtual unsigned GetXsize() const
        {
            return width;
        }
        virtual void SetXsize(unsigned n)
        {
            width = n;
        }
        virtual void DoCRLF()
        {
            Write("\n",1);
        }
        void Write(const void* buf, size_t n) override
        {
            if(!n) return;
            if(!fp) B_ERROR(52);
            if(std::fwrite(buf,1,n,fp)!=n || std::fflush(fp)) B_ERROR_Errno();
            auto* p=static_cast<const char*>(buf);
            for(size_t i=0;i<n;++i)
                column=(p[i]=='\n' || p[i]=='\r') ? 0 : column+1;
        }
    };
