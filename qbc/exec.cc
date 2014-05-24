#include <cstdlib>
#include <unistd.h> // sleep

#include "exec.hh"
#include "error.hh"
#include "gosub.hh"
#include "stream.hh"
#include "gfx.hh"

namespace
{
    std::string cmdline;
}

void B_LibInit(int argc, char** argv)
{
    for(int a=1; a<argc; ++a)
    {
        if(a > 1) cmdline += ' ';
        cmdline += argv[a];
    }
    GFX_Init();
}

void B_LibDone()
{
    GFX_Done();
}

void B_StmtEND(int code)
{
    B_LibDone();
    std::exit(code);

    fprintf(stderr, "Eh, huh? std::exit returned?\n"); fflush(stderr);
}

void B_StmtSYSTEM(int code)
{
    B_StmtEND(code);
}

void B_StmtSTOP()
{
    B_LibDone();
    std::abort();
}

void B_CLEAR(int ds_size,int,int ss_size, bool in_sub)
{
    if(in_sub)
    {
        B_ERROR(5);
        // QuickBASIC throws "illegal function call"
        // if CLEAR called from inside a SUB. Not sure why.
    }

    ds_size=ds_size; // ignored
    ss_size=ss_size; // ignored

    GosubStack.clear(); // Defined to do so in QB manual

    B_StmtCLOSE(); // Close all open files

    ON_ERROR_GOTO_NOWHERE();

    /* This clears possible active error. */
    if(B_ERR_VALUE)
    {
        B_RESUME_TO(cont);
    cont:;
    }
}

void B_DummyLoop(unsigned long n_iterations)
{
    /* If the code uses dummy loops, let's
     * pretend we're a slow computer.
     * This makes Nibbles play nice.
     */
    usleep(n_iterations * 100);
}

const std::string& B_FuncCOMMAND_S()
{
    return cmdline;
}

