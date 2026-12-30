#include <cstdlib>
#include "macro/inputstreambase.hh"

    std::string InputStreamBase::Field(bool numeric)
    {
        if(failed) return {};
        if(!numbered && at_end) { failed = true; return {}; }

        auto space = [](int c) { return c == ' ' || c == '\t'; };
        int c = Next();
        while(space(c) || (numbered && c == '\n')) c = Next();
        if(numbered && c < 0) B_ERROR(62);

        std::string value;
        if(!numeric && c == '"')
        {
            while((c = Next()) >= 0 && c != '\n' && c != '"')
                value += char(c);
            if(c != '"') failed = true;
            else
            {
                do c = Next(); while(space(c));
                if(c >= 0 && c != '\n' && c != ',') failed = true;
            }
        }
        else
        {
            while(c >= 0 && c != ',' && c != '\n')
            {
                if(numbered && numeric && space(c))
                {
                    do c = Next(); while(space(c));
                    if(c >= 0 && c != ',' && c != '\n') PutBack(c);
                    break;
                }
                value += char(c);
                c = Next();
            }
            while(!value.empty() && space(value.back())) value.pop_back();
        }
        at_end = c < 0 || c == '\n';
        return value;
    }

    long double InputStreamBase::Number()
    {
        std::string text = Field(true);
        for(char& c: text) if(c == 'D' || c == 'd') c = 'E';
        char* end;
        long double n = std::strtold(text.c_str(), &end);
        if(end == text.c_str() || end != text.c_str()+text.size())
            failed = true;
        return n;
    }
