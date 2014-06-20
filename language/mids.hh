//$TOKEN        MID$
//$STATEMENT    (V,N,N)=S

    void B_StmtMID_S(std::string& target, int offset, int number, const std::string& input)
    {
        std::size_t offs = offset-1; // unsigned
        if(number < 0 || std::size_t(offset+number) >= target.size()) B_ERROR(5); // illegal function call
        target.replace(offs, number, input);
    }

//$TOKEN        MID$
//$STATEMENT    (V,N)=S

    void B_StmtMID_S(std::string& target, int offset, const std::string& input)
    {
        std::size_t offs = offset-1; // unsigned
        if(number < 0 || offs >= target.size()) B_ERROR(5); // illegal function call
        target.replace(offs, number, input);
    }

//$TOKEN        MID$
//$STR_FUNCTION (S,N,N)

    std::string B_FuncMID_S(const std::string& s, int pos, int count)
    {
        std::size_t p = pos-1; // unsigned
        if(unlikely(pos <= 0 || count < 0)) B_ERROR(5);
        if(p >= s.size()) return {};
        return s.substr(p, count);
    }

    std::string B_FuncMID_S(std::string&& s, int pos, int count)
    {
        std::size_t p = pos-1; // unsigned
        if(unlikely(pos <= 0 || count < 0)) B_ERROR(5);
        if(p >= s.size()) return {};
        s.erase(p+count);
        s.erase(0, p);
        return std::move(s);
    }

//$TOKEN        MID$
//$STR_FUNCTION (S,N)

    std::string B_FuncMID_S(const std::string& s, int pos)
    {
        std::size_t p = pos-1; // unsigned
        if(unlikely(pos <= 0)) B_ERROR(5);
        if(p >= s.size()) return {};
        return s.substr(p);
    }

    std::string B_FuncMID_S(std::string&& s, int pos)
    {
        std::size_t p = pos-1; // unsigned
        if(unlikely(pos <= 0)) B_ERROR(5);
        s.erase(0, p);
        return std::move(s);
    }
