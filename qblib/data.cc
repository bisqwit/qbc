#include "data.hh"

void B_READ_DO(BAS_DBL& target, const char* input)
{
    if(!*input) { err: B_ERROR(2); return; } /* SYNTAX ERROR */
    char*end=0;
    /* FIXME: Not support for &H, &O yet */
    target = strtod(input,&end);
    if(*end) goto err;
}
