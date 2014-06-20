#include "macro/varptr_tags.hh"

    // VARPTR_Read*() are used by DRAW and PLAY.
    template<typename CharP>
    long double VARPTR_ReadNum(CharP s)
    {
        unsigned long offs = 0;
        for(unsigned n=0; n<sizeof(offs); ++n)
        {
            offs |= ((unsigned long)((unsigned char)s[n+1])) << (n*8);
        }
        switch( (unsigned char) s[0])
        {
            case VARPTR_TAG_SGN: return *reinterpret_cast<const BAS_SNG*>(offs);
            case VARPTR_TAG_DBL: return *reinterpret_cast<const BAS_DBL*>(offs);
            case VARPTR_TAG_FLT: return *reinterpret_cast<const BAS_FLT*>(offs);

            case VARPTR_TAG_BYTE: return *reinterpret_cast<const BAS_BYTE*>(offs);
            case VARPTR_TAG_INT: return *reinterpret_cast<const BAS_INT*>(offs);
            case VARPTR_TAG_LNG: return *reinterpret_cast<const BAS_LNG*>(offs);
            case VARPTR_TAG_OFFS: return *reinterpret_cast<const BAS_OFFS*>(offs);

            case VARPTR_TAG_UBYTE: return *reinterpret_cast<const BAS_UBYTE*>(offs);
            case VARPTR_TAG_UINT: return *reinterpret_cast<const BAS_UINT*>(offs);
            case VARPTR_TAG_ULONG: return *reinterpret_cast<const BAS_ULONG*>(offs);
            case VARPTR_TAG_UOFFS: return *reinterpret_cast<const BAS_UOFFS*>(offs);

            default: B_ERROR(5);
        }
        return 0;
    }
