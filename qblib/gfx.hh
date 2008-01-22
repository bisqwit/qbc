
void B_StmtCLS(int type);
void B_StmtWIDTH(int w,int h);
void B_StmtSCREEN(int mode,int color,int apage,int vpage);
void B_StmtCOLOR(int fg,int bg=-1,int border=-1);
void B_StmtLOCATE(int row,int col,int c_vis,int c_start,int c_stop=-1);
void B_StmtLOCATE(int row,int col,int c_vis);
void B_StmtLOCATE(int row,int col=-1);
static inline void B_StmtLOCATE() {} // does nothing

int B_FuncCSRLIN();
int B_FuncPOS(int);
