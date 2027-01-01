//$TOKEN        INPUT$
//$STR_FUNCTION (N,F)

#include "macro/stream_input.hh"

    std::string B_FuncINPUT_S(int n, int filenumber) B_TRACE_BEGIN
    {
        if(n<0) B_ERROR(5);
        return GET_STREAM_INPUT(filenumber).Input_N(n);
    }
    B_TRACE_END(n,filenumber)


//$TOKEN        INPUT$
//$STR_FUNCTION (N)

#include "macro/stdin.hh"

    std::string B_FuncINPUT_S(int n)                 B_TRACE_BEGIN
    {
        if(n<0) B_ERROR(5);
        return GET_STDIN().Input_N(n);
    }
    B_TRACE_END(n)
