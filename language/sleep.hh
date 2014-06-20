//$TOKEN        SLEEP
//$STATEMENT    n

#include <unistd.h> // usleep
#include "macro/screen_terminal.hh"

    // FIXME: How about graphics modes?

    void B_StmtSLEEP(double duration = -1.0)
    {
        B_RerenderTextScreen();

        /* Waits until either the duration has elapsed
         * or an ON event occurs.
         */
        while(duration > 1e-6 || duration == -1.0)
        {
            int waitlen = duration * 10;
            if(duration == -1.0) waitlen = 100;
            if(SLang_input_pending(waitlen)) return;

            if(duration != -1.0)
                duration -= waitlen / 10.0;

            usleep((int)(duration * 1e6));
            duration -= (int)(duration * 1e6) / 1e6;
        }
    }
