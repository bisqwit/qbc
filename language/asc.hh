//$TOKEN        ASC
//$STATEMENT    (V,N)=N

    void B_StmtASC(std::string& s, int offset, int n) // MID$(s, offset, 1) = CHR$(value) (qb64 extension)
    {
        std::size_t p = offset-1; // produces unsigned
        if(unlikely(p >= s.size())) B_ERROR(5); // illegal function call
        if(unlikely(n < 0 || n > 255)) B_ERROR(5); // illegal function call
        s[p] = (char)n;
    }

//$TOKEN        ASC
//$NUM_FUNCTION (S)

    BAS_UBYTE B_FuncASC(const std::string& s)
    {
        if(unlikely(s.empty())) B_ERROR(5); // illegal function call
        return (unsigned char) s[0];
    }
