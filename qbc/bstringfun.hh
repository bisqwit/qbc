#ifndef bqtQBlibBstringFunHH
#define bqtQBlibBstringFunHH

#include "math.hh"
#include "types.hh"
#include "data.hh"

const BAS_STR B_FuncSPACE_S(long n);

const BAS_STR B_FuncSTRING_S(long n, const BAS_STR& s);
const BAS_STR B_FuncSTRING_S(long n, int i);

const BAS_STR B_FuncCHR_S(long n) __attribute__((regparm(2)));

const BAS_STR B_FuncSTR_S(BAS_DBL d);
const BAS_STR B_FuncSTR_S(BAS_ULONG i);
const BAS_STR B_FuncSTR_S(BAS_LNG i);

const BAS_STR B_FuncHEX_S(BAS_ULONG i);
const BAS_STR B_FuncHEX_S(BAS_LNG i);

const BAS_STR B_FuncOCT_S(BAS_ULONG i);
const BAS_STR B_FuncOCT_S(BAS_LNG i);

const BAS_STR B_FuncqbcBIN_S(BAS_ULONG i);
const BAS_STR B_FuncqbcBIN_S(BAS_LNG i);

BAS_INT B_FuncASC(const BAS_STR& s);

static inline const BAS_STR B_FuncSTR_S(BAS_SGN i)   { return B_FuncSTR_S(BAS_DBL(i)); }
static inline const BAS_STR B_FuncSTR_S(BAS_BYTE i)  { return B_FuncSTR_S(BAS_LNG(i)); }
static inline const BAS_STR B_FuncSTR_S(BAS_INT  i)  { return B_FuncSTR_S(BAS_LNG(i)); }
static inline const BAS_STR B_FuncSTR_S(BAS_UBYTE i) { return B_FuncSTR_S(BAS_ULONG(i)); }
static inline const BAS_STR B_FuncSTR_S(BAS_UINT  i) { return B_FuncSTR_S(BAS_ULONG(i)); }

static inline const BAS_STR B_FuncHEX_S(BAS_SGN i)   { return B_FuncHEX_S(BAS_LNG(std::round(i))); }
static inline const BAS_STR B_FuncHEX_S(BAS_DBL i)   { return B_FuncHEX_S(BAS_LNG(std::round(i))); }
static inline const BAS_STR B_FuncHEX_S(BAS_UINT i)  { return B_FuncHEX_S(BAS_ULONG(i)); }
static inline const BAS_STR B_FuncHEX_S(BAS_UBYTE i) { return B_FuncHEX_S(BAS_ULONG(i)); }
static inline const BAS_STR B_FuncHEX_S(BAS_INT i)   { return B_FuncHEX_S(BAS_LNG(i)); }
static inline const BAS_STR B_FuncHEX_S(BAS_BYTE i)  { return B_FuncHEX_S(BAS_LNG(i)); }

static inline const BAS_STR B_FuncOCT_S(BAS_SGN i)   { return B_FuncOCT_S(BAS_LNG(std::round(i))); }
static inline const BAS_STR B_FuncOCT_S(BAS_DBL i)   { return B_FuncOCT_S(BAS_LNG(std::round(i))); }
static inline const BAS_STR B_FuncOCT_S(BAS_UINT i)  { return B_FuncOCT_S(BAS_ULONG(i)); }
static inline const BAS_STR B_FuncOCT_S(BAS_UBYTE i) { return B_FuncOCT_S(BAS_ULONG(i)); }
static inline const BAS_STR B_FuncOCT_S(BAS_INT i)   { return B_FuncOCT_S(BAS_LNG(i)); }
static inline const BAS_STR B_FuncOCT_S(BAS_BYTE i)  { return B_FuncOCT_S(BAS_LNG(i)); }

static inline const BAS_STR B_FuncqbcBIN_S(BAS_SGN i)   { return B_FuncqbcBIN_S(BAS_LNG(std::round(i))); }
static inline const BAS_STR B_FuncqbcBIN_S(BAS_DBL i)   { return B_FuncqbcBIN_S(BAS_LNG(std::round(i))); }
static inline const BAS_STR B_FuncqbcBIN_S(BAS_UINT i)  { return B_FuncqbcBIN_S(BAS_ULONG(i)); }
static inline const BAS_STR B_FuncqbcBIN_S(BAS_UBYTE i) { return B_FuncqbcBIN_S(BAS_ULONG(i)); }
static inline const BAS_STR B_FuncqbcBIN_S(BAS_INT i)   { return B_FuncqbcBIN_S(BAS_LNG(i)); }
static inline const BAS_STR B_FuncqbcBIN_S(BAS_BYTE i)  { return B_FuncqbcBIN_S(BAS_LNG(i)); }

static inline long B_FuncLEN(const BAS_STR& s) { return s.size(); }

BAS_INT B_ASC_MID(const BAS_STR& s, int offset);   // ASC(MID$(s, offset, 1))          (optimization )
void B_StmtASC(BAS_STR& s, int offset, int value); // MID$(s, offset, 1) = CHR$(value) (qb64 extension)

int B_FuncINSTR(         const BAS_STR& haystack, const BAS_STR& needle);
int B_FuncINSTR(int pos, const BAS_STR& haystack, const BAS_STR& needle);

const BAS_STR B_FuncUCASE_S(const BAS_STR& s);
const BAS_STR B_FuncLCASE_S(const BAS_STR& s);

const BAS_STR B_FuncUTRIM_S(const BAS_STR& s);
const BAS_STR B_FuncLTRIM_S(const BAS_STR& s);

const BAS_STR B_FuncLEFT_S(const BAS_STR& s, int count);
const BAS_STR B_FuncRIGHT_S(const BAS_STR& s, int count);

const BAS_STR B_FuncMID_S(const BAS_STR& s, int pos, int count=-1);

static inline long double B_FuncVAL(const BAS_STR& s)
{
    long double result;
    B_ReadGeneric<long double, true, false, 0,0>(result, s.c_str());
    return result;
}

void B_StmtLSET(std::string& result, const std::string& input);
void B_StmtRSET(std::string& result, const std::string& input);

void B_StmtMID_S(std::string& target, int offset, int number, const std::string& input);

#endif
