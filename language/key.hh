//$TOKEN        KEY
//$STATEMENT    <OFF> +-1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        KEY
//$STATEMENT    <ON> +1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        KEY
//$STATEMENT    <LIST> +2
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        KEY
//$STATEMENT    N,S
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        KEY
//$STATEMENT    (N) <OFF> +-1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        KEY
//$STATEMENT    (N) <ON> +1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        KEY
//$STATEMENT    (N) <STOP> +0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON KEY
//$STATEMENT    (N) <GOSUB> 0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON KEY
//$STATEMENT    (N) <GOSUB> L
//$NAME         B_Unsupported($1,&&$2)
#include "macro/unsupported.hh"
