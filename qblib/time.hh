#ifndef bqtQBlibTimeHH
#define bqtQBlibTimeHH

#include <qblib/types.hh>

extern "C" {
extern BAS_SGN B_FuncTIMER();
extern BAS_STR B_FuncDATE_S();
extern BAS_STR B_FuncTIME_S();
extern void B_StmtTIME_S(const BAS_STR& );
extern void B_StmtDATE_S(const BAS_STR& );
}

#endif
