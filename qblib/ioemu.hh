#ifndef bqtQBlibIOemuHH
#define bqtQBlibIOemuHH

#include <qblib/types.hh>

extern "C" {

int B_FuncINP(int port);
void B_StmtOUT(int port, int value);
void B_StmtWAIT(int port, int andvalue, int xorvalue=0);

void B_StmtDEFSEG(int seg = -1);

int B_FuncPEEK(int addr);
void B_StmtPOKE(int addr, int value);

void IOemu_tick(const struct timeval& tv);

}

#endif
