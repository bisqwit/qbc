//$TOKEN        LINE
//$STATEMENT    [<STEP>](N,N) - [<STEP>](N,N),o,'BF'?,N
//$NAME         B_Rectangle(true, $*)

#include "macro/rectangle.hh"

//$TOKEN        LINE
//$STATEMENT                  - [<STEP>](N,N),o,'BF'?,N
//$NAME         B_Rectangle(true, true,0,0, $*)

#include "macro/rectangle.hh"

//$TOKEN        LINE
//$STATEMENT    [<STEP>](N,N) - [<STEP>](N,N),o,'B'?,N
//$NAME         B_Rectangle(false, $*)

#include "macro/rectangle.hh"

//$TOKEN        LINE
//$STATEMENT                  - [<STEP>](N,N),o,'B'?,N
//$NAME         B_Rectangle(false, true,0,0, $*)

#include "macro/rectangle.hh"

//$TOKEN        LINE
//$STATEMENT    [<STEP>](N,N) - [<STEP>](N,N)?,o?,?,N

#include "macro/screen_line.hh"

//$TOKEN        LINE
//$STATEMENT                  - [<STEP>](N,N)?,o?,?,N
//$NAME         B_StmtLINE(true,0,0, $*)

#include "macro/screen_line.hh"
