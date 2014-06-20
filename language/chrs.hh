//$TOKEN        CHR$
//$STR_FUNCTION (N)

    std::string B_FuncCHR_S(long n) __attribute__((regparm(2)));
    std::string B_FuncCHR_S(long n)
    {
        if(unlikely(n < 0 || n > 255)) B_ERROR(5); // illegal function call"
        return std::string( std::size_t(1), char(n) );
    }
