//$TOKEN        RESUME
//$STATEMENT    <NEXT>
//$NAME         goto* B_Resume_Execute(0)

//$TOKEN        RESUME
//$STATEMENT    Z
//$NAME         goto* B_RESUME_Execute(1)

//$TOKEN        RESUME
//$STATEMENT    L
//$NAME         do { B_Resume_Execute(2); goto $1; } while(0)

//$TOKEN        RESUME
//$STATEMENT    
//$NAME         goto* B_RESUME_Execute(1)
