#include <cstdio>
#include "binding.hh"

void SetDefVarType(char begin, char end, char type)
{
    /* TODO */
    
    fprintf(stderr, "DEF-%c characters %c-%c\n", type, begin, end);
}

void SetMetaDynamic()
{
    fprintf(stderr, "Meta $DYNAMIC\n");
}

void SetMetaStatic()
{
    fprintf(stderr, "Meta $STATIC\n");
}

IdentifierLookupResult IdentifierLookup(const std::string& varname)
{
    IdentifierLookupResult res;
    memset(&res,0,sizeof(res));
    
    return res;
}

