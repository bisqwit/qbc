//$TOKEN        LEFT$
//$STR_FUNCTION (S,N)

    std::string B_FuncLEFT_S(const std::string& s, long count)
    {
        if(unlikely(count < 0)) B_ERROR(5);
        if((std::size_t)count >= s.size()) return s;
        return s.substr(0, count);
    }

    std::string B_FuncLEFT_S(std::string&& s, long count)
    {
        if(unlikely(count < 0)) B_ERROR(5);
        if(likely((std::size_t)count < s.size()))
            s.erase(count);
        return std::move(s);
    }
