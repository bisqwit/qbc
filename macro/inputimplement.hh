#include <map>
#include <memory> // shared_ptr
#include <sstream>
#include "macro/inputstreambase.hh"

    class InputImplement: public InputStreamBase
    {
    protected:
        bool InputError;
        bool GotEOL;
    public:
        virtual void InputTo(BAS_INT& target)
        {
            long l = InputLong(); target = l;
            if(l < -32768 || l > 32767) GotOverflow();
        }
        virtual void InputTo(BAS_BYTE& target)
        {
            long l = InputLong(); target = l;
            if(l < -128 || l > 127) GotOverflow();
        }
        virtual void InputTo(BAS_UINT& target)
        {
            long l = InputLong(); target = l;
            if(l < 0 || l > 65535) GotOverflow();
        }
        virtual void InputTo(BAS_UBYTE& target)
        {
            long l = InputLong(); target = l;
            if(l < 0 || l > 255) GotOverflow();
        }
        virtual void InputTo(BAS_SNG& target)
        {
            target = InputLong();
        }
        virtual void InputTo(BAS_DBL& target)
        {
            target = InputLong();
        }
        virtual void InputTo(BAS_FLT& target)
        {
            target = InputLong();
        }
        virtual void InputTo(BAS_LNG& target)
        {
            long double l = InputLong(); target = l;
            if(l < -2147483648.0
            || l > 2147483647.0) GotOverflow();
        }
        virtual void InputTo(BAS_ULONG& target)
        {
            long double l = InputLong(); target = l;
            if(l < 0 || l > ~0u) GotOverflow();
        }
        virtual void InputTo(BAS_OFFS& target)
        {
            target = InputLong();
        }
        virtual void InputTo(BAS_UOFFS& target)
        {
            auto l = InputLong(); target = l;
            if(l < 0) GotOverflow();
        }
        virtual void InputTo(std::string& target)
        {
            // anything until comma or eol or eof
            // ignore spaces at beginning and end
            // if quote encountered while string empty, parse until quote or eol or eof.
            //    After quote, ignore spaces.
            target = "";
            bool quotemode = false;
            bool hadquote  = false;
            for(;;)
            {
                int ch = InputChar();
                if(ch == -1) break;
                if((target.empty() || hadquote) && (ch == ' ' || ch == '\t')) continue;

                /*fprintf(stderr, "gotc(%c)\n", ch);*/

                if(ch == '"' && target.empty()) { quotemode = true; continue; }
                if(ch == '"' && quotemode) { quotemode=false; hadquote=true; continue; }
                if(ch == ',' && !quotemode) break;
                if(hadquote) { InputError = true; break; }
                target += (char)ch;
            }
            std::size_t p=0;
            while(p < target.size() && (target[p]==' ' || target[p]=='\t')) ++p;
            target.erase(target.begin(), target.begin()+p); // LTRIM_S

            /*fprintf(stderr, "target(%s)err(%d)\n",
                target.c_str(), (int)InputError);*/
        }

    protected:
        virtual int InputChar() = 0;
        virtual void GotOverflow() = 0;

        long double InputLong()
        {
            // anything until comma or eol or eof
            // ignore spaces at beginning and end

            std::string target;
            for(;;)
            {
                int ch = InputChar();
                if(ch == -1) break;
                if(target.empty() && (ch == ' ' || ch == '\t')) continue;

                if(ch == ',') break;
                target += (char)ch;
            }

            char* endptr;
            const char* beginptr = target.c_str();
            long double res = strtold(beginptr, &endptr);
            /*fprintf(stderr, "res(%lf)begin(%s)end(%s)\n",
                (double)res,
                beginptr,
                endptr);*/

            if(endptr == beginptr) { InputError = true; return 0.0; }
            while(*endptr)
            {
                if(*endptr != ' ' && *endptr != '\t') { InputError = true; break; }
                ++endptr;
            }
            return res;
        }
        bool FinishInput()
        {
            while(!GotEOL)
            {
                int ch = InputChar();
                if(ch == -1) break;
                if(ch != ' ' || ch != '\t')
                {
                    //fprintf(stderr, "Finish: '%c'?\n", ch);
                    InputError = true; return false;
                }
            }
            return InputError;
        }
    };
