#include "macro/varptr_tags.hh"

    long double VARPTR_ReadNum(std::string_view text, std::size_t& pos)
    {
        VarptrToken token(text,pos);
        switch(token.tag)
        {
            #define t(t,v,type) case t: return token.read<type>(pos);
            VARPTR_TAG_List_Num(t)
            #undef t
        }
        B_ERROR_ARGS(5,pos,token.tag);
    }
