//$TOKEN        KEY
//$STATEMENT    <OFF> +-1
//$NAME         B_KeyDisplay($*)
#include "macro/key.hh"

//$TOKEN        KEY
//$STATEMENT    <ON> +1
//$NAME         B_KeyDisplay($*)
#include "macro/key.hh"

//$TOKEN        KEY
//$STATEMENT    <LIST> +2
//$NAME         B_KeyDisplay($*)
#include "macro/key.hh"

//$TOKEN        KEY
//$STATEMENT    N,S
//$NAME         B_DefineKey($*)
#include "macro/key.hh"

//$TOKEN        KEY
//$STATEMENT    (N) <OFF> +-1
//$NAME         B_KeyControl($*)
#include "macro/key.hh"

//$TOKEN        KEY
//$STATEMENT    (N) <ON> +1
//$NAME         B_KeyControl($*)
#include "macro/key.hh"

//$TOKEN        KEY
//$STATEMENT    (N) <STOP> +0
//$NAME         B_KeyControl($*)
#include "macro/key.hh"

//$TOKEN        ON KEY
//$STATEMENT    (N) <GOSUB> 0
//$NAME         B_OnKey($1,0)
#include "macro/key.hh"

//$TOKEN        ON KEY
//$STATEMENT    (N) <GOSUB> L
//$NAME         B_OnKey($1,$2)
#include "macro/key.hh"
