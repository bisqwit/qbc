#ifndef bqtQBlibExecHH
#define bqtQBlibExecHH

#include <qblib/types.hh>

extern "C" {

void B_StmtSYSTEM(int code = 0) __attribute__((noreturn));
void B_StmtEND(int code = 0)    __attribute__((noreturn));
void B_StmtSTOP();

void B_CLEAR(int ds_size, int, int ss_size, bool in_sub);

void B_LibInit();
void B_LibDone();

void B_StmtBEEP();

void B_DummyLoop(unsigned long n_iterations);

}

#endif
