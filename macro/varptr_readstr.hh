#include "macro/varptr_tags.hh"

    // VARPTR_Read*() are used by DRAW and PLAY.
    template<typename CharP>
    const std::string& VARPTR_ReadStr(CharP s)
    {
        unsigned long offs = 0;
        for(unsigned n=0; n<sizeof(offs); ++n)
        {
            offs |= ((unsigned long)((unsigned char)s[n+1])) << (n*8);
        }
        switch(s[0])
        {
            case VARPTR_TAG_STR: break;
            default: B_ERROR(5);
        }
        return *reinterpret_cast<const std::string*>(offs);
    }
