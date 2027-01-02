//$TOKEN        PEN
//$STATEMENT    <OFF> +-1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        PEN
//$STATEMENT    <ON> +1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        PEN
//$STATEMENT    <STOP> +0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON PEN
//$STATEMENT    <GOSUB> 0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON PEN
//$STATEMENT    <GOSUB> L
//$NAME         B_Unsupported(B_LABEL_ADDRESS($1))
#include "macro/unsupported.hh"


//$TOKEN        PEN
//$NUM_FUNCTION (N)
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"
