//$TOKEN        DATE$
//$STATEMENT    =S

#include "macro/times.hh"

#include "macro/times_dates.hh"

    void B_StmtDATE_S(const std::string& d)
    B_TRACE_BEGIN
    {
        // accepted formats:  mm-dd-yy, mm-dd-yyyy, mm/dd/yy, mm/dd/yyyy
        TrySetTime(d + " " + B_FuncTIME_S()); // date + time
    }
    B_TRACE_END(d)

//$TOKEN        DATE$
//$STR_FUNCTION 

#include "macro/dates.hh"
