//$TOKEN        VARPTR$
//$STR_FUNCTION (V)

#include "macro/varptr_tags.hh"

    const std::string B_FuncVARPTR_S(int typetag, unsigned long offs)
    {
        std::string result(1, (char)typetag);
        for(unsigned n=0; n<sizeof(offs); ++n)
        {
            result += (char)( (offs >> (n*8)) & 0xFF );
        }
        return result;
    }
    std::string B_FuncVARPTR_S(const BAS_BYTE& s) { return B_FuncVARPTR_S(VARPTR_TAG_BYTE, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_UBYTE& s) { return B_FuncVARPTR_S(VARPTR_TAG_UBYTE, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_INT& s) { return B_FuncVARPTR_S(VARPTR_TAG_INT, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_UINT& s) { return B_FuncVARPTR_S(VARPTR_TAG_UINT, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_SNG& s) { return B_FuncVARPTR_S(VARPTR_TAG_SGN, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_DBL& s) { return B_FuncVARPTR_S(VARPTR_TAG_DBL, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_FLT& s) { return B_FuncVARPTR_S(VARPTR_TAG_FLT, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_LNG& s) { return B_FuncVARPTR_S(VARPTR_TAG_LNG, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_OFFS& s) { return B_FuncVARPTR_S(VARPTR_TAG_OFFS, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_ULONG& s) { return B_FuncVARPTR_S(VARPTR_TAG_ULONG, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const BAS_UOFFS& s) { return B_FuncVARPTR_S(VARPTR_TAG_UOFFS, B_FuncVARPTR(s)); }
    std::string B_FuncVARPTR_S(const std::string& s) { return B_FuncVARPTR_S(VARPTR_TAG_STR, B_FuncVARPTR(s)); }
