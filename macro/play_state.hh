#include "macro/play.hh"
#include "macro/traps.hh"
#include <cmath>

    static unsigned B_PlayLimit = 0;
    void B_OnPlay(double limit,unsigned target)
    {
        limit=std::nearbyint(limit);
        if(!(limit>=1 && limit<=Player::Capacity)) B_ERROR(5);
        play_queue.Reclaim();
        B_PlayLimit=unsigned(limit);
        B_PlayTrap.bind(target);
        B_NoteStarted=[](unsigned left) {
            if(left+1==B_PlayLimit) B_PlayTrap.signal();
        };
        B_CheckPlay=[] { play_queue.Reclaim(); };
        if(target) B_EnableTraps();
    }
    void B_StmtPLAY_state(int mode)
    {
        play_queue.Reclaim();
        B_PlayTrap.control(mode);
    }
