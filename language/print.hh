// LPRINT and PRINT are far from trivial:
//
// SPC(N) and TAB(N) are properly handled here.
//
//    state -1 (begin)
//        <PRINT> #N, <USING> S  -> UsingFormatter($2).DoParam(GET_STREAM_OUTPUT($1),$*) -> state 3
//        <PRINT>     <USING> S  -> UsingFormatter($1).DoParam(GET_STDOUT(),         $*) -> state 3
//        <LPRINT>    <USING> S  -> UsingFormatter($1).DoParam(GET_PRINTER(),        $*) -> state 3
//        <PRINT> #N,            -> GET_STREAM_OUTPUT($1) << $% -> state 5 (!)
//        <PRINT>                -> GET_STDOUT()          << $% -> state 0
//        <LPRINT>               -> GET_PRINTER()         << $% -> state 0
//
//    state 0 (last was begin)
//        <SPC> ( N )          -> PrintSPCtag{$1}   -> state 2
//        <TAB> ( N )          -> PrintTABtag{$1}   -> state 2
//        ;                                         -> state 1
//        ,                    -> PrintNextTABtag   -> state 1
//        +" " <STR$> ( N )    -> $1                -> state 2
//        S                    -> $1                -> state 2
//        +" " N +" "          -> $1 $2 $3          -> state 2
//        else    <<           -> PrintCRLFtag{}    -> end
//
//    state 1 (last was delim):
//        <SPC> ( N )          -> PrintSPCtag{$1}   -> state 2
//        <TAB> ( N )          -> PrintTABtag{$1}   -> state 2
//        ;                                         -> state 1
//        ,                    -> PrintNextTABtag{} -> state 1
//        +" " <STR$> ( N )    -> $1                -> state 2
//        S                    -> $1                -> state 2
//        +" " N +" "          -> $1 $2 $3          -> state 2
//        else    <<                                -> end
//
//    state 2 (last was expression):
//        <SPC> ( N )          -> PrintSPCtag{$1}   -> state 2 + WARNING "Run-in expression (expected ';' or ',' between expressions)"
//        <TAB> ( N )          -> PrintTABtag{$1}   -> state 2 + WARNING "Run-in expression (expected ';' or ',' between expressions)"
//        ;                                         -> state 1
//        ,                    -> PrintNextTABtag{} -> state 1
//        +" " <STR$> ( N )    -> $1                -> state 2
//        S                    -> $1                -> state 2 + WARNING "Run-in expression (expected ';' or ',' between expressions)"
//        +" " N +" "          -> $1 $2 $3          -> state 2 + WARNING "Run-in expression (expected ';' or ',' between expressions)"
//        else    <<           -> PrintCRLFtag{}    -> end
//
//    state 5 (last was comma, needs at least one expression)
//        <SPC> ( N )          -> PrintSPCtag{$1}   -> state 2
//        <TAB> ( N )          -> PrintTABtag{$1}   -> state 2
//        +" " <STR$> ( N )    -> $1                -> state 2
//        S                    -> $1                -> state 2
//        +" " N +" "          -> $1 $2 $3          -> state 2
//
//    state 3
//        ;                                         -> state 4
//        ,                                         -> state 4
//        else                 -> PrintCRLFtag{}    -> end
//    state 4
//        E                    -> $1                -> state 3
//        else                                      -> end
//
// The special parser token "WU" generates state 3.
// The special parser token "WP" generates state 0.
// The special parser token "WF" generates state 5.

//$TOKEN        PRINT
//$STATEMENT    #N, <USING> S WU
//$NAME         UsingFormatter($2).DoParam(GET_STREAM_OUTPUT($1),$*)
#include "macro/stream_output.hh"
#include "macro/print_using.hh"
#include "macro/print_methods.hh"

//$TOKEN        PRINT
//$STATEMENT        <USING> S WU
//$NAME         UsingFormatter($1).DoParam(GET_STDOUT(),$*)
#include "macro/stdout.hh"
#include "macro/print_using.hh"
#include "macro/print_methods.hh"

//$TOKEN        LPRINT
//$STATEMENT        <USING> S WU
//$NAME         UsingFormatter($1).DoParam(GET_PRINTER(),$*)
#include "macro/stream_printer.hh"
#include "macro/print_using.hh"
#include "macro/print_methods.hh"

//$TOKEN        PRINT
//$STATEMENT    #N, WF
//$NAME         GET_STREAM_OUTPUT($1) <<$%
#include "macro/stream_output.hh"
#include "macro/print_methods.hh"

//$TOKEN        PRINT
//$STATEMENT    WP
//$NAME         GET_STDOUT() <<$%
#include "macro/stdout.hh"
#include "macro/print_methods.hh"

//$TOKEN        LPRINT
//$STATEMENT    WP
//$NAME         GET_PRINTER() <<$%
#include "macro/stream_printer.hh"
#include "macro/print_methods.hh"
