//$TOKEN        NOISE
//$STATEMENT    N,N,N

#include "macro/mixer.hh"

    /* Noise modes: 0..3 = periodic noise
     *              4..7 = white noise
     *              0,4: clock / 512
     *              1,5: clock / 1024
     *              2,6: clock / 2048
     *              3,7: pitch = playchannel[2].pitch
     */
    /* BEEP, SOUND and PLAY are mutually exclusive. NOISE can be layered over any. */
    void B_StmtNOISE(int mode/*0..7*/, int volume/*0..15*/, int duration/*PIT ticks*/)
    B_TRACE_BEGIN
    {
        if(unsigned(mode)>7 || unsigned(volume)>15 || unsigned(duration)>65535) B_ERROR(5);
        if(duration) mixer.AddNoise(mode, volume, duration * 65536ULL);
        // Don't WaitSound() here, it's supposed to be queued.
    }
    B_TRACE_END(mode,volume,duration)
