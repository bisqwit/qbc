#ifndef bqtQBlibBstringFunHH
#define bqtQBlibBstringFunHH

#include "math.hh"
#include "types.hh"
#include "read.hh"

const std::string B_FuncSPACE_S(long n);

const std::string B_FuncSTRING_S(long n, const std::string& s);
const std::string B_FuncSTRING_S(long n, int i);

const std::string B_FuncCHR_S(long n) __attribute__((regparm(2)));

const std::string B_FuncSTR_S(BAS_DBL d);
const std::string B_FuncSTR_S(BAS_ULONG i);
const std::string B_FuncSTR_S(BAS_LNG i);

const std::string B_FuncHEX_S(BAS_ULONG i);
const std::string B_FuncHEX_S(BAS_LNG i);

const std::string B_FuncOCT_S(BAS_ULONG i);
const std::string B_FuncOCT_S(BAS_LNG i);

const std::string B_FuncqbcBIN_S(BAS_ULONG i);
const std::string B_FuncqbcBIN_S(BAS_LNG i);

BAS_INT B_FuncASC(const std::string& s);

static inline const std::string B_FuncSTR_S(BAS_SGN i)   { return B_FuncSTR_S(BAS_DBL(i)); }
static inline const std::string B_FuncSTR_S(BAS_BYTE i)  { return B_FuncSTR_S(BAS_LNG(i)); }
static inline const std::string B_FuncSTR_S(BAS_INT  i)  { return B_FuncSTR_S(BAS_LNG(i)); }
static inline const std::string B_FuncSTR_S(BAS_UBYTE i) { return B_FuncSTR_S(BAS_ULONG(i)); }
static inline const std::string B_FuncSTR_S(BAS_UINT  i) { return B_FuncSTR_S(BAS_ULONG(i)); }

static inline const std::string B_FuncHEX_S(BAS_SGN i)   { return B_FuncHEX_S(BAS_LNG(std::round(i))); }
static inline const std::string B_FuncHEX_S(BAS_DBL i)   { return B_FuncHEX_S(BAS_LNG(std::round(i))); }
static inline const std::string B_FuncHEX_S(BAS_UINT i)  { return B_FuncHEX_S(BAS_ULONG(i)); }
static inline const std::string B_FuncHEX_S(BAS_UBYTE i) { return B_FuncHEX_S(BAS_ULONG(i)); }
static inline const std::string B_FuncHEX_S(BAS_INT i)   { return B_FuncHEX_S(BAS_LNG(i)); }
static inline const std::string B_FuncHEX_S(BAS_BYTE i)  { return B_FuncHEX_S(BAS_LNG(i)); }

static inline const std::string B_FuncOCT_S(BAS_SGN i)   { return B_FuncOCT_S(BAS_LNG(std::round(i))); }
static inline const std::string B_FuncOCT_S(BAS_DBL i)   { return B_FuncOCT_S(BAS_LNG(std::round(i))); }
static inline const std::string B_FuncOCT_S(BAS_UINT i)  { return B_FuncOCT_S(BAS_ULONG(i)); }
static inline const std::string B_FuncOCT_S(BAS_UBYTE i) { return B_FuncOCT_S(BAS_ULONG(i)); }
static inline const std::string B_FuncOCT_S(BAS_INT i)   { return B_FuncOCT_S(BAS_LNG(i)); }
static inline const std::string B_FuncOCT_S(BAS_BYTE i)  { return B_FuncOCT_S(BAS_LNG(i)); }

static inline const std::string B_FuncqbcBIN_S(BAS_SGN i)   { return B_FuncqbcBIN_S(BAS_LNG(std::round(i))); }
static inline const std::string B_FuncqbcBIN_S(BAS_DBL i)   { return B_FuncqbcBIN_S(BAS_LNG(std::round(i))); }
static inline const std::string B_FuncqbcBIN_S(BAS_UINT i)  { return B_FuncqbcBIN_S(BAS_ULONG(i)); }
static inline const std::string B_FuncqbcBIN_S(BAS_UBYTE i) { return B_FuncqbcBIN_S(BAS_ULONG(i)); }
static inline const std::string B_FuncqbcBIN_S(BAS_INT i)   { return B_FuncqbcBIN_S(BAS_LNG(i)); }
static inline const std::string B_FuncqbcBIN_S(BAS_BYTE i)  { return B_FuncqbcBIN_S(BAS_LNG(i)); }

static inline long B_FuncLEN(const std::string& s) { return s.size(); }

BAS_INT B_ASC_MID(const std::string& s, int offset);   // ASC(MID$(s, offset, 1))          (optimization )
void B_StmtASC(std::string& s, int offset, int value); // MID$(s, offset, 1) = CHR$(value) (qb64 extension)

int B_FuncINSTR(         const std::string& haystack, const std::string& needle);
int B_FuncINSTR(int pos, const std::string& haystack, const std::string& needle);

const std::string B_FuncUCASE_S(const std::string& s);
const std::string B_FuncLCASE_S(const std::string& s);

const std::string B_FuncUTRIM_S(const std::string& s);
const std::string B_FuncLTRIM_S(const std::string& s);

const std::string B_FuncLEFT_S(const std::string& s, int count);
const std::string B_FuncRIGHT_S(const std::string& s, int count);

const std::string B_FuncMID_S(const std::string& s, int pos, int count=-1);

static inline long double B_FuncVAL(const std::string& s)
{
    long double result;
    B_ReadGeneric<long double, false>(result, s.c_str());
    return result;
}

void B_StmtLSET(std::string& result, const std::string& input);
void B_StmtRSET(std::string& result, const std::string& input);

void B_StmtMID_S(std::string& target, int offset, int number, const std::string& input);

#endif
