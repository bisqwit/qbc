#include "macro/inputstreambase.hh"

    void InputStreamBase::InputTo(std::string& target)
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
            if(!quotemode && (target.empty() || hadquote) && (ch == ' ' || ch == '\t')) continue;

            /*fprintf(stderr, "gotc(%c)\n", ch);*/

            if(ch == '"' && target.empty() && !quotemode && !hadquote) { quotemode = true; continue; }
            if(ch == '"' && quotemode) { quotemode=false; hadquote=true; continue; }
            if(ch == ',' && !quotemode) break;
            if(hadquote) { InputError = true; break; }
            target += (char)ch;
        }
        if(!hadquote && !quotemode)
            while(!target.empty() && (target.back()==' ' || target.back()=='\t')) target.pop_back();
    }

    long double InputStreamBase::InputLong()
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

    bool InputStreamBase::FinishInput()
    {
        while(!GotEOL)
        {
            int ch = InputChar();
            if(ch == -1) break;
            if(ch != ' ' && ch != '\t')
            {
                //fprintf(stderr, "Finish: '%c'?\n", ch);
                return (InputError = true);
            }
        }
        return InputError;
    }
