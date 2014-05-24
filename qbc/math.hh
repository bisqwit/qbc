#ifndef bqtQblibMathHH
#define bqtQblibMathHH

#include <cmath>

namespace std
{
    static inline BAS_UBYTE fabs(BAS_UBYTE n) { return n; }
    static inline BAS_UINT  fabs(BAS_UINT n)  { return n; }
    static inline BAS_ULONG fabs(BAS_ULONG n) { return n; }
    static inline BAS_UBYTE fabs(BAS_BYTE n)  { return n<0 ? -n : n; }
    static inline BAS_UINT  fabs(BAS_INT n)   { return n<0 ? -n : n; }
    static inline BAS_ULONG fabs(BAS_LNG n)   { return n<0 ? -n : n; }
}

static inline int B_FuncSGN(BAS_UBYTE n) { return n>0; }
static inline int B_FuncSGN(BAS_UINT n) { return n>0; }
static inline int B_FuncSGN(BAS_ULONG n) { return n>0; }
static inline int B_FuncSGN(BAS_BYTE n) { return n<0 ? -1 : n>0 ? 1 : 0; }
static inline int B_FuncSGN(BAS_INT n) { return n<0 ? -1 : n>0 ? 1 : 0; }
static inline int B_FuncSGN(BAS_LNG n) { return n<0 ? -1 : n>0 ? 1 : 0; }
template<typename T>
static inline int B_FuncSGN(const T& n) { return n<0 ? -1 : n>0 ? 1 : 0; }

long long int B_FuncCLNG(long double a);
long long int B_FuncCINT(long double a);
long long int B_FuncINT(long double a);

static inline long B_FuncCLNG(int a) { return a; }
static inline long B_FuncCLNG(unsigned a) { return a; }
static inline long B_FuncCLNG(short a) { return a; }
static inline long B_FuncCLNG(unsigned short a) { return a; }
static inline long B_FuncCLNG(unsigned char a) { return a; }
static inline long B_FuncCLNG(signed char a) { return a; }
static inline long B_FuncCLNG(long a) { return a; }
static inline long long B_FuncCLNG(unsigned long a) { return a; }
static inline long long B_FuncCLNG(long long a) { return a; }

static inline int B_FuncINT(unsigned char a) { return a; }
static inline int B_FuncINT(signed char a) { return a; }
static inline int B_FuncINT(unsigned short a) { return a; }
static inline int B_FuncINT(signed short a) { return a; }
static inline int B_FuncINT(int a) { return a; }
static inline int B_FuncCINT(unsigned char a) { return a; }
static inline int B_FuncCINT(signed char a) { return a; }
static inline int B_FuncCINT(unsigned short a) { return a; }
static inline int B_FuncCINT(signed short a) { return a; }
static inline int B_FuncCINT(int a) { return a; }

static inline int B_FuncINT(float a) { return (int)a; }

static inline long long int B_FuncCINT(float a) { return B_FuncCINT( (long double)a ); }
static inline long long int B_FuncCLNG(float a) { return B_FuncCLNG( (long double)a ); }
static inline long long int B_FuncCINT(double a) { return B_FuncCINT( (long double)a ); }
static inline long long int B_FuncCLNG(double a) { return B_FuncCLNG( (long double)a ); }

#define B_FuncCSNG(a) (a)
#define B_FuncCDBL(a) (a)

#endif
