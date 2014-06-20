#include "macro/inputimplement.hh"
#include "macro/error_from_errno.hh"

    /* File input */
    class QbFIstream: public InputImplement
    {
    public:
        FILE* fp;
        std::vector<char> buffer;
    public:
        QbFIstream(int fd, unsigned reclen=0) : fp(fd < 0 ? nullptr : fdopen(fd, "r"))
        {
            if(fd < 0) return;
            if(!fp) std::perror("fdopen(\"r\"\051"); // \051 codes for ')'
            else if(reclen) { buffer.resize(reclen); std::setvbuf(fp, &buffer[0], _IOFBF, reclen); }
        }

        virtual void ReadLine(std::string& target)
        {
            target = "";
            for(;;)
            {
                int c = InputChar();
                if(c == '\r') continue;
                if(c == '\n' || c == -1) break;
                target += (char) c;
            }
        }

        virtual void BeginInput()
        {
            InputError = false;
            GotEOL     = false;
            // File:
            //   Do nothing. InputTo reads file.
        }

        virtual bool EndInputOkp()
        {
            // File:
            //   Return false if InputTo failed, true otherwise.
            if(InputError) return false;
            return !FinishInput();
        }

        virtual std::string Input_N(size_t n)
        {
            std::string buf(n, '\0');
            size_t res = fread(&buf[0], 1, n, fp);
            if(res == 0)
            {
                if(ferror(fp)) { clearerr(fp); B_ERROR_Errno(); }
            }
            buf.erase(buf.begin() + res, buf.end());
            return buf;
        }

        virtual int InputChar()
        {
         retry:;
            int res = fgetc(fp);
            if(res == '\r') goto retry;
            if(res == EOF || res == '\n') { GotEOL = true; return -1; }
            return res;
        }

        virtual void GotOverflow()
        {
            B_ERROR(6); // overflow
            InputError = true;
        }
    };
