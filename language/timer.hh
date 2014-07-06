//$TOKEN        TIMER
//$NUM_FUNCTION 

#include <sys/time.h>
#include <cmath>      /* for std::floor */

#include "macro/screen_terminal.hh"

    BAS_SNG B_FuncTIMER()
    {
        B_RerenderTextScreen();

        struct timeval tv;
        gettimeofday(&tv, 0);

        time_t midnight = tv.tv_sec;
        struct tm tm;
        localtime_r(&midnight, &tm);
        tm.tm_sec = 0;
        tm.tm_min = 0;
        tm.tm_hour = 0;
        midnight = std::mktime(&tm);

        float result = (tv.tv_sec - midnight) + tv.tv_usec * 1e-6f;
        //return result;

        /* Artificially add a 18.2 hz precision for QB compatibility */
        const float precision = 65536.0f / 0x1234DD;
        //const float precision = 0.5;

        return std::floor(result / precision) * precision;
    }



//$TOKEN        TIMER
//$STATEMENT    <OFF> +-1
//$NAME         B_StmtTIMER_state($*)

    #warning "FIXME: TIMER ON/OFF/STOP unimplemented"

//$TOKEN        TIMER
//$STATEMENT    <ON> +1
//$NAME         B_StmtTIMER_state($*)

    #warning "FIXME: TIMER ON/OFF/STOP unimplemented"

//$TOKEN        TIMER
//$STATEMENT    <STOP> +0
//$NAME         B_StmtTIMER_state($*)

    #warning "FIXME: TIMER ON/OFF/STOP unimplemented"

//$TOKEN        ON TIMER
//$STATEMENT    (N) <GOSUB> 0

    #warning "FIXME: ON TIMER unimplemented"

//$TOKEN        ON TIMER
//$STATEMENT    (N) <GOSUB> L

    #warning "FIXME: ON TIMER unimplemented"
