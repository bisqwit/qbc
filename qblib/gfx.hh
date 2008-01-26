#ifndef bqtQBlibGraphicsHH
#define bqtQBlibGraphicsHH

#include <cstdio> // for size_t

#include <qblib/string.hh>

void B_StmtVIEWPRINT(int from=-1, int to=-1);
int B_FuncSCREEN(int y,int x, int colorflag=0);
void B_ScreenPOKE(int x,int y, int colorflag, int value);

void B_StmtCLS(int type);
void B_StmtWIDTH(int w,int h);
void B_StmtSCREEN(int mode,int color,int apage,int vpage);
void B_StmtCOLOR(int fg,int bg=-1,int border=-1);
void B_StmtLOCATE(int row,int col,int c_vis,int c_start,int c_stop=-1);
void B_StmtLOCATE(int row,int col,int c_vis);
void B_StmtLOCATE(int row,int col=-1);
static inline void B_StmtLOCATE() {} // without parameters, it does nothing

int B_FuncCSRLIN();
int B_FuncPOS(int=0);
int B_FuncWIDTH();

void GFX_OutS(const char* buffer, size_t nbytes);

void GFX_Init();
void GFX_Done();

const BAS_STR B_FuncINKEY_S(); // in gfx_term.cc

#endif
