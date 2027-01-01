//$TOKEN        SOUND
//$STATEMENT    N,N

#include "macro/squarewave.hh"

    /* BEEP, SOUND and PLAY are mutually exclusive. NOISE can be layered over any. */
    void B_StmtSOUND(int freq, int duration/*PIT ticks*/)
    B_TRACE_BEGIN
    {
        if(freq < 1 || freq > long(PITrate/2)) B_ERROR(5); // illegal function call
        // Note: For QBASIC, the lower limit is 37 and upper limit is 32767.
        // We are a bit more relaxed.

        if(duration<0 || duration>65535) B_ERROR(5);

        /* FIXME: SOUND() should push audio through the same player as PLAY does. */
        static SquareWavePlayer sound_player(PITrate);
        sound_player.Generate(freq, duration * 65536LL);
        WaitSound();
    }
    B_TRACE_END(freq,duration)
