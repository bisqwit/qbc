#include "data.hh"

void B_READ_DO(BAS_DBL& target, const char* input)
{
    if(!*input) { err: B_ERROR(2); return; } /* SYNTAX ERROR */
    void*end=0;
    target = strtod(input,&end);
    if(*end) goto err;
}
