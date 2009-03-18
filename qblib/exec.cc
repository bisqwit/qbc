#include <cstdlib>
#include "exec.hh"
#include "error.hh"
#include "gosub.hh"
#include "stream.hh"
#include "gfx.hh"

void B_LibInit()
{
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
    throw "STOP";
}

void B_CLEAR(int ds_size,int,int ss_size, bool in_sub)
{
    /* Note: If called from within a SUB,
     * QuickBASIC throws error 5 (Illegal function call).
     * We, however tolerate such usage...
     */
    
    ds_size=ds_size; // ignored
    ss_size=ss_size; // ignored
    
    GosubStack.clear(); // Defined to do so in QB manual
    
    /* TODO: Close all open files */
    
    ON_ERROR_GOTO_NOWHERE();
    
    /* This clears possible active error. */
    if(B_ERR_VALUE)
    {
        /* This is wrong. It should return to where CLEAR
         * was issued, not to where the error occurred.
         */
        B_RESUME_NEXT();
    }
}

void B_StmtBEEP()
{
    GET_STDOUT() << (char)7;
}


void B_DummyLoop(unsigned long n_iterations)
{
    /* If the code uses dummy loops, let's
     * pretend we're a slow computer.
     * This makes Nibbles play nice.
     */
    usleep(n_iterations * 100);
}

const BAS_STR B_FuncVARPTR_S(int typetag, unsigned long offs)
{
    BAS_STR result;
    result += (char)typetag;
    for(unsigned n=0; n<sizeof(offs); ++n)
    {
        result += (char)( (offs >> (n*8)) & 0xFF );
    }
    return result;
}

long double VARPTR_ReadNum(const char* s)
{
    unsigned long offs = 0;
    for(unsigned n=0; n<sizeof(offs); ++n)
    {
        offs |= ((unsigned long)((unsigned char)s[n+1])) << (n*8);
    }
    switch(s[0])
    {
        case VARPTR_TAG_INT: return *reinterpret_cast<const BAS_INT*>(offs);
        case VARPTR_TAG_SGN: return *reinterpret_cast<const BAS_SGN*>(offs);
        case VARPTR_TAG_DBL: return *reinterpret_cast<const BAS_DBL*>(offs);
        case VARPTR_TAG_LNG: return *reinterpret_cast<const BAS_LNG*>(offs);
        default: B_ERROR(5);
    }
    return 0;
}

const BAS_STR& VARPTR_ReadStr(const char* s)
{
    unsigned long offs = 0;
    for(unsigned n=0; n<sizeof(offs); ++n)
    {
        offs |= ((unsigned long)((unsigned char)s[n+1])) << (n*8);
    }
    switch(s[0])
    {
        case VARPTR_TAG_STR: break;
        default: B_ERROR(5);
    }
    return *reinterpret_cast<const BAS_STR*>(offs);
}
