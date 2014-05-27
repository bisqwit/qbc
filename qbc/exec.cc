#include <cstdlib>
#include <cstdio>

#include "exec.hh"
#include "gfx.hh"
#include "error.hh"

void B_LibInit()
{
    GFX_Init();
}

void B_LibDone()
{
    GFX_Done();
}

void B_StmtSTOP()
{
    B_ERROR(80); // STOP
}
