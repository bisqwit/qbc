#include <cstdio>
#include "macro/inputstreambase.hh"
#include "macro/error_from_errno.hh"

    class QbFIstream: public InputStreamBase
    {
        FILE* fp;
        int Next() override
        {
            int c = std::fgetc(fp);
            if(c == '\r')
            {
                c = std::fgetc(fp);
                if(c != EOF && c != '\n') PutBack(c);
                if(std::ferror(fp)) B_ERROR_Errno();
                return '\n';
            }
            if(c == EOF && std::ferror(fp)) B_ERROR_Errno();
            return c;
        }
        void PutBack(int c) override
        {
            if(std::ungetc(c,fp) == EOF) B_ERROR(57);
        }
    public:
        explicit QbFIstream(FILE* stream) : InputStreamBase(true), fp(stream) {}

        template<B_WritableString String>
        void ReadLine(String& target)
        {
            std::string line;
            for(;;)
            {
                int c = Next();
                if(c == EOF && line.empty()) B_ERROR(62);
                if(c == '\n' || c == EOF) break;
                line += char(c);
            }
            target = std::move(line);
        }

        std::string Input_N(int n)
        {
            if(n < 0 || n > 32767) B_ERROR(5);
            std::string buf(n, '\0');
            if(std::fread(buf.data(), 1, n, fp) != std::size_t(n))
            {
                if(std::ferror(fp)) B_ERROR_Errno();
                B_ERROR(62);
            }
            return buf;
        }
    };
