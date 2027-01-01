//$TOKEN        BEEP
//$STATEMENT    

#include "macro/tty.hh"

    void B_StmtBEEP()
    {
        // Should we maybe instead PRINT CHR$(7); ?
        char beep = '\a';
        // Always write to physical console,
        // rather than to whatever stdout is redirected.
        if(B_TtyOutput()) B_Write(&beep, 1);
        /* FIXME: In both textmode and in graphics mode,
         *        QBASIC's BEEP writes '\a' to stdout.
         *        If stdout is redirected, it writes to file.
         *        If stdout is not redirected, it produces a sound.
         *        We cannot rely on the user's terminal producing
         *        accurate sound, so we must emulate it.
         *        This sound should be a 896 Hz square wave beep 496 ms seconds long.
         */
    }
