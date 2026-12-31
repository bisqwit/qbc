//$TOKEN        TIMER
//$NUM_FUNCTION 

#include <sys/time.h>
#include <cmath>      /* for std::floor */
#include <ctime>      /* for std::mktime */

#include "macro/screen.hh"

    BAS_SNG B_FuncTIMER()
    {
        CurScreen->GraphicsQueueFlush();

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

        /* Artificially restrict to 18.2 Hz precision for QB compatibility */
        const float precision = 65536.0f / 0x1234DD;
        return std::floor(result / precision) * precision;
    }



//$TOKEN        TIMER
//$STATEMENT    <OFF> +-1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        TIMER
//$STATEMENT    <ON> +1
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        TIMER
//$STATEMENT    <STOP> +0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON TIMER
//$STATEMENT    (N) <GOSUB> 0
//$NAME         B_Unsupported($*)
#include "macro/unsupported.hh"

//$TOKEN        ON TIMER
//$STATEMENT    (N) <GOSUB> L
//$NAME         B_Unsupported($1,&&$2)
#include "macro/unsupported.hh"
