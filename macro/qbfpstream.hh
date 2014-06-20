#include <vector>
#include <cstdio>

#include "macro/printstreambase.hh"
#include "macro/error_from_errno.hh"

    /* File writing */
    class QbFPstream: public PrintStreamBase
    {
    public:
        FILE* fp;
        int xpos;
        std::vector<char> buffer;
    public:
        QbFPstream(int fd, unsigned reclen=0) : fp(fd < 0 ? nullptr : fdopen(fd, "w")), xpos(0)
        {
            if(fd < 0) return;
            if(!fp) std::perror("fdopen(\"w\"\051"); // \051 codes for ')'
            else if(reclen) { buffer.resize(reclen); std::setvbuf(fp, &buffer[0], _IOFBF, reclen); }
        }

        virtual unsigned GetXpos() const
        {
            return xpos;
        }
        virtual unsigned GetXsize() const
        {
            return 65535;
        }
        virtual void DoCRLF()
        {
            fputc('\n', fp);
            fflush(fp);
        }
        virtual void Write(const void* buf, size_t n)
        {
            size_t res = fwrite(buf, 1, n, fp);
            if(!res) B_ERROR_Errno();
            fflush(fp);
        }
    };
