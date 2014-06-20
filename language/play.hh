//$TOKEN        PLAY
//$NUM_FUNCTION (N)

#include "macro/play.hh"

    int  B_FuncPLAY(int=0)
    {
        // FIXME: Return number of notes in queue
        return PlayEventTriggered;
    }

//$TOKEN        PLAY
//$STATEMENT    <OFF>
//$NAME         B_StmtPLAY_OFF();

#include "macro/play.hh"

    void B_StmtPLAY_OFF()
    {
        PlayMode = TrappingForgotten;
        CheckPlayEventTrigger();
    }

//$TOKEN        PLAY
//$STATEMENT    <ON>
//$NAME         B_StmtPLAY_ON();

#include "macro/play.hh"

    void B_StmtPLAY_ON()
    {
        PlayMode = TrappingActive;
        CheckPlayEventTrigger();
    }


//$TOKEN        PLAY
//$STATEMENT    <STOP>
//$NAME         B_StmtPLAY_STOP();

#include "macro/play.hh"

    void B_StmtPLAY_STOP()
    {
        PlayMode = TrappingQueued;
        CheckPlayEventTrigger();
    }

//$TOKEN        PLAY
//$STATEMENT    %S

#include "macro/play.hh"

    void B_StmtPLAY(const std::string& pattern)
    {
        play_parsers[0].OnPlayKey();
        play_parsers[0].Feed(pattern);
        IteratePlay();
    }
    void B_StmtPLAY(const std::string& pattern, const std::string& p2)
    {
        play_parsers[0].OnPlayKey();
        play_parsers[0].Feed(pattern);
        play_parsers[1].Feed(p2);
        IteratePlay();
    }
    void B_StmtPLAY(const std::string& pattern, const std::string& p2, const std::string& p3)
    {
        play_parsers[0].OnPlayKey();
        play_parsers[0].Feed(pattern);
        play_parsers[1].Feed(p2);
        play_parsers[2].Feed(p3);
        IteratePlay();
    }

//$TOKEN        ON PLAY
//$STATEMENT    (N) <GOSUB> Z
//$NAME         ON_PLAY_GOSUB_NOWHERE();

#include "macro/play.hh"

    #define ON_PLAY_GOSUB_NOWHERE() PlayHandler = nullptr

//$TOKEN        ON PLAY
//$STATEMENT    (N) <GOSUB> L
//$NAME         ON_PLAY_GOSUB($1, $2);

#include "macro/play.hh"

    #define ON_PLAY_GOSUB(n,label)  do { PlayThreshold = (n); PlayHandler = &&label; } while(0)
