#include "macro/varptr_tags.hh"

    // VARPTR_Read*() are used by DRAW and PLAY.
    template<typename CharP>
    long double VARPTR_ReadNum(CharP s)
    {
        std::uintptr_t offs = 0;
        for(unsigned n=0; n<sizeof(offs); ++n)
        {
            offs |= ((std::uintptr_t)((unsigned char)s[n+1])) << (n*8);
        }
        switch( (unsigned char) s[0])
        {
            #define t(t,v,type) case t: return *reinterpret_cast<const type*>(offs);
            VARPTR_TAG_List_Num(t)
            #undef t
        }
        B_ERROR(5);
    }
