//$TOKEN        STRING$
//$STR_FUNCTION (N,N)

    std::string B_FuncSTRING_S(long n, int i)
    {
        if(n < 0 || i < 0 || i > 255) B_ERROR_ARGS(5,n,i); // illegal function call
        return std::string(n, (char) i);
    }

//$TOKEN        STRING$
//$STR_FUNCTION (N,S)

    std::string B_FuncSTRING_S(long n, const std::string& s)
    {
        if(n < 0 || s.empty()) B_ERROR_ARGS(5,n,s); // illegal function call
        return std::string(n, s[0]);
    }
