//$TOKEN        COM
//$STATEMENT    (N) <OFF> +-1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        COM
//$STATEMENT    (N) <ON> +1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        COM
//$STATEMENT    (N) <STOP> +0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON COM
//$STATEMENT    (N) <GOSUB> 0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON COM
//$STATEMENT    (N) <GOSUB> L
//$NAME         B_Unsupported($1,&&$2)
#include "macro/unsupported.hh"
