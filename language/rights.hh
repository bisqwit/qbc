//$TOKEN        RIGHT$
//$STR_FUNCTION (S,N)

    std::string B_FuncRIGHT_S(const std::string& s, long count)
    {
        if(unlikely(count < 0)) B_ERROR(5);
        if((std::size_t)count >= s.size()) return s;
        return s.substr(s.size()-count, count);
    }

    std::string B_FuncRIGHT_S(std::string&& s, long count)
    {
        if(unlikely(count < 0)) B_ERROR(5);
        if((std::size_t)count < s.size())
            s.erase(0, s.size()-count);
        return std::move(s);
    }
