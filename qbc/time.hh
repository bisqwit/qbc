#ifndef bqtQBlibTimeHH
#define bqtQBlibTimeHH

#include "types.hh"

extern "C" {
extern BAS_SGN B_FuncTIMER();
extern std::string B_FuncDATE_S();
extern std::string B_FuncTIME_S();
extern void B_StmtTIME_S(const std::string& );
extern void B_StmtDATE_S(const std::string& );
}

#endif
