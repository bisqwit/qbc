//$TOKEN        _SNDRAWOPEN
//$STATEMENT    N

#include "macro/rawaudio.hh"

    void      B_Stmt_SNDRAWOPEN(BAS_LNG handle)
    {
        auto i = RawHandles.find(handle);
        if(i == RawHandles.end())
            RawHandles.insert( {handle, mixer.GetStereoChannel()} );
    }
