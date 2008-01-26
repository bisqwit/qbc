#include <math.h>

#include <qblib/types.hh>

extern "C" {

inline BAS_DBL  B_FuncINT(BAS_DBL n) { return trunc(n); }
extern BAS_DBL  B_FuncVAL(const BAS_STR& s);

}
