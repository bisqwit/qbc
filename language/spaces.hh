//$TOKEN        SPACE$
//$STR_FUNCTION (N)

    inline std::string B_FuncSPACE_S(long n)
    {
        if(n < 0) [[unlikely]] B_ERROR_ARGS(5,n); // illegal function call
        return std::string(n, ' ');
    }
