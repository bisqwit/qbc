#include <string.h>
#include <stdio.h>
#include <ctype.h>

typedef struct bufferi
{
    ssize_t alku;
    ssize_t size;
}buff;

extern char *b;
extern buff source, recname, buffernum, savesource;

extern ssize_t source_ptr, SourceEnd;
extern ssize_t dest_alku, dest_ptr;
extern ssize_t swap_ptr;
extern ssize_t table_ptr;

extern ssize_t savesourceptr;

extern int synerr,ok;
extern long Riveja;

#define debug1 printf("** Debug: "
#define debug2 );__debug();
