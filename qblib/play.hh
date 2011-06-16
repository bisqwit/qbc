#ifndef bqtQBlibPlayHH
#define bqtQBlibPlayHH

#include <qblib/types.hh>

extern void* PlayHandler;

extern void B_StmtPLAY(const BAS_STR& pattern);
extern void B_StmtPLAY(const BAS_STR& pattern, const BAS_STR& p2);
extern void B_StmtPLAY(const BAS_STR& pattern, const BAS_STR& p2, const BAS_STR& p3);

#define ON_PLAY_GOTO(label)    PlayHandler = &&label
#define ON_PLAY_GOTO_NOWHERE() PlayHandler = 0

#endif
