#ifndef bqtQBlibIOemuHH
#define bqtQBlibIOemuHH

#include "types.hh"

extern int B_DefSeg;

extern "C" {

int B_FuncINP(int port) __attribute__((regparm(1)));
void B_StmtOUT(int port, int value) __attribute__((regparm(2)));
void B_StmtWAIT(int port, int andvalue, int xorvalue=0);

int B_FuncPEEK(std::size_t addr) __attribute__((regparm(1)));
void B_StmtPOKE(std::size_t addr, int value) __attribute__((regparm(2)));

}

#endif
