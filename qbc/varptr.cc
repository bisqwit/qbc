#include "types.hh"
#include "error.hh"
#include "likely.hh"
#include "exec.hh"

const std::string B_FuncVARPTR_S(int typetag, unsigned long offs)
{
    std::string result(1, (char)typetag);
    for(unsigned n=0; n<sizeof(offs); ++n)
    {
        result += (char)( (offs >> (n*8)) & 0xFF );
    }
    return result;
}

long double VARPTR_ReadNum(const char* s)
{
    unsigned long offs = 0;
    for(unsigned n=0; n<sizeof(offs); ++n)
    {
        offs |= ((unsigned long)((unsigned char)s[n+1])) << (n*8);
    }
    switch( (unsigned char) s[0])
    {
        case VARPTR_TAG_SGN: return *reinterpret_cast<const BAS_SGN*>(offs);
        case VARPTR_TAG_DBL: return *reinterpret_cast<const BAS_DBL*>(offs);

        case VARPTR_TAG_BYTE: return *reinterpret_cast<const BAS_BYTE*>(offs);
        case VARPTR_TAG_INT: return *reinterpret_cast<const BAS_INT*>(offs);
        case VARPTR_TAG_LNG: return *reinterpret_cast<const BAS_LNG*>(offs);

        case VARPTR_TAG_UBYTE: return *reinterpret_cast<const BAS_UBYTE*>(offs);
        case VARPTR_TAG_UINT: return *reinterpret_cast<const BAS_UINT*>(offs);
        case VARPTR_TAG_ULONG: return *reinterpret_cast<const BAS_ULONG*>(offs);

        default: B_ERROR(5);
    }
    return 0;
}

const std::string& VARPTR_ReadStr(const char* s)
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
