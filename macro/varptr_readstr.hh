#include "macro/varptr_tags.hh"

    std::string_view VARPTR_ReadStr(std::string_view text, std::size_t& pos)
    {
        VarptrToken token(text,pos);
        if(token.tag == VARPTR_TAG_STR && token.width)
        {
            pos += VARPTR_LENGTH;
            return {reinterpret_cast<const char*>(token.address), token.width};
        }
        switch(token.tag)
        {
            #define t(t,v,type) case t: return token.read<type>(pos);
            VARPTR_TAG_List_Str(t)
            #undef t
        }
        B_ERROR_ARGS(5,pos,token.tag);
    }
