//$TOKEN        RESUME
//$STATEMENT    <NEXT>
//$NAME         goto* B_RESUME_Execute(0)

//$TOKEN        RESUME
//$STATEMENT    0
//$NAME         goto* B_RESUME_Execute(1)

//$TOKEN        RESUME
//$STATEMENT    L
//$NAME         do { B_RESUME_Execute(2); goto $1; } while(0)

//$TOKEN        RESUME
//$STATEMENT    
//$NAME         goto* B_RESUME_Execute(1)
