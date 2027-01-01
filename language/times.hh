//$TOKEN        TIME$
//$STATEMENT    =S

#include "macro/dates.hh"

#include "macro/times_dates.hh"

    void B_StmtTIME_S(const std::string& t)
    B_TRACE_BEGIN
    {
        // accepted formats: hh, hh:mm, hh:mm:ss
        TrySetTime(B_FuncDATE_S() + " " + t); // date + time
    }
    B_TRACE_END(t)

//$TOKEN        TIME$
//$STR_FUNCTION 

#include "macro/times.hh"
