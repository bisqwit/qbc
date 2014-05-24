#ifndef bqtQblibMathHH
#define bqtQblibMathHH

#include <cmath>

/* FIX: Round down
   INT: Round towards zero
  CINT: Convert type and round towards nearest integer
  CLNG: Convert type and round towards nearest long
 */

namespace std
{
    // These are extensions for convenience.
    // Should maybe really use std::abs(), but... oh well.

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

#endif
