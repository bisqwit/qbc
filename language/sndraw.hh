//$TOKEN        _SNDRAW
//$STATEMENT    N
//$NAME         B_Stmt_SNDRAWleft($*)

#include "language/sndrawopen.hh"

    void      B_Stmt_SNDRAWleft(double left)
    {
        B_Stmt_SNDRAWOPEN(-1);
        short samples[2] = { short(32767 * left), short(32767 * left) };
        mixer.AddSamples(RawHandles.find(-1)->second, samples, 1);
    }

//$TOKEN        _SNDRAW
//$STATEMENT    N,N

#include "language/sndrawopen.hh"

    void      B_Stmt_SNDRAW(double left, double right)
    {
        B_Stmt_SNDRAWOPEN(-1);

        short samples[2] = { short(32767 * left), short(32767 * right) };
        mixer.AddSamples(RawHandles.find(-1)->second, samples, 1);
    }

//$TOKEN        _SNDRAW
//$STATEMENT    N,N,N

#include "language/sndrawopen.hh"

    void      B_Stmt_SNDRAW(double left, double right, long handle)
    {
        B_Stmt_SNDRAWOPEN(handle);

        short samples[2] = { short(32767 * left), short(32767 * right) };
        mixer.AddSamples(RawHandles.find(handle)->second, samples, 1);
    }

//$TOKEN        _SNDRAW
//$STATEMENT    N, ,N
//$NAME         B_Stmt_SNDRAW($*)

#include "language/sndrawopen.hh"

    void      B_Stmt_SNDRAW(double left, long handle)
    {
        B_Stmt_SNDRAWOPEN(handle);

        short samples[2] = { short(32767 * left), short(32767 * left) };
        mixer.AddSamples(RawHandles.find(handle)->second, samples, 1);
    }
