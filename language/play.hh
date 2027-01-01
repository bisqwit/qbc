//$TOKEN        PLAY
//$NUM_FUNCTION (N)
#include "macro/play.hh"

    int B_FuncPLAY(double)
    {
        play_queue.Reclaim();
        return Background ? int(play_queue.Notes()) : 0;
    }

//$TOKEN        PLAY
//$STATEMENT    <OFF> +-1
//$NAME         B_StmtPLAY_state($*)

#include "macro/play_state.hh"

//$TOKEN        PLAY
//$STATEMENT    <ON> +1
//$NAME         B_StmtPLAY_state($*)

#include "macro/play_state.hh"

//$TOKEN        PLAY
//$STATEMENT    <STOP> +0
//$NAME         B_StmtPLAY_state($*)

#include "macro/play_state.hh"

//$TOKEN        PLAY
//$STATEMENT    %S

#include "macro/play.hh"

    void B_PLAY_Iter(unsigned voices) { IteratePlay(voices); }
    template<typename...T>
    void B_PLAY_Iter(unsigned chno, std::string_view pattern, T&&... rest)
    B_TRACE_BEGIN
    {
        play_parsers[chno].Feed(pattern);
        B_PLAY_Iter(chno+1, std::forward<T>(rest)...);
    }
    B_TRACE_END(chno,pattern)
    template<typename...T>
    void B_StmtPLAY(T&&... rest)
    {
        if(sizeof...(rest)>3) B_ERROR(5);
        // A trapped error in an earlier string must not replay its prefix.
        using Timing = PlayParser::Timing;
        auto timing = Timing::Nominal;
#ifdef QBC_PLAY_PC_TIMING
        if(sizeof...(rest)==1) timing = Timing::PC;
#endif
#ifdef QBC_PLAY_TANDY_TIMING
        if(sizeof...(rest)>1) timing = Timing::Tandy;
#endif
        for(auto& player : play_parsers)
        {
            player.Discard();
            player.timing = timing;
        }
        B_PLAY_Iter(0, std::forward<T>(rest)...);
    }

//$TOKEN        ON PLAY
//$STATEMENT    (N) <GOSUB> 0
//$NAME         B_OnPlay($1,0)
#include "macro/play_state.hh"

//$TOKEN        ON PLAY
//$STATEMENT    (N) <GOSUB> L
//$NAME         B_OnPlay($1,$2)
#include "macro/play_state.hh"
