#include <cstdlib>
#include "exec.hh"

void B_END()
{
    std::exit(EXIT_SUCCESS);
}

void B_STOP()
{
    std::abort();
}

void B_CLEAR(int ds_size,int,int ss_size)
{
    ds_size=ds_size; // ignored
    ss_size=ss_size; // ignored
    
    GosubStack.clear(); // Defined to do so in QB manual
}

