//$TOKEN        WRITE
//$STATEMENT    #N, E ?, % E
//$NAME         B_WriteItems(GET_STREAM_OUTPUT($1),$*)
#include "macro/stream_output.hh"
#include "macro/write_items.hh"

//$TOKEN        WRITE
//$STATEMENT    #N,
//$NAME         GET_STREAM_OUTPUT($1).DoCRLF()
#include "macro/stream_output.hh"

//$TOKEN        WRITE
//$STATEMENT    E ?, % E
//$NAME         B_WriteItems(GET_STDOUT(),$*)
#include "macro/stdout.hh"
#include "macro/write_items.hh"

//$TOKEN        WRITE
//$STATEMENT
//$NAME         GET_STDOUT().DoCRLF()
#include "macro/stdout.hh"
