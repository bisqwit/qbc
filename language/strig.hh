//$TOKEN        STRIG
//$STATEMENT    (N) <OFF> +-1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        STRIG
//$STATEMENT    (N) <ON> +1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        STRIG
//$STATEMENT    (N) <STOP> +0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON STRIG
//$STATEMENT    (N) <GOSUB> 0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON STRIG
//$STATEMENT    (N) <GOSUB> L
//$NAME         B_Unsupported($1,&&$2)
#include "macro/unsupported.hh"


//$TOKEN        STRIG
//$NUM_FUNCTION (N)

    #warning "FIXME: STRIG function is unimplemented"
    int B_FuncSTRIG(int) { B_ERROR(73); }
