#ifndef bqtQBlibIOemuHH
#define bqtQBlibIOemuHH

#include <qblib/types.hh>

extern "C" {

int B_FuncINP(int port) __attribute__((regparm(1)));
void B_StmtOUT(int port, int value) __attribute__((regparm(2)));
void B_StmtWAIT(int port, int andvalue, int xorvalue=0);

void B_StmtDEFSEG(int seg = -1);

int B_FuncPEEK(int addr) __attribute__((regparm(1)));
void B_StmtPOKE(int addr, int value) __attribute__((regparm(2)));

void IOemu_tick(const struct timeval& tv);

}

#endif
