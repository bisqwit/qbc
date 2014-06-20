//$TOKEN        LTRIM$
//$STR_FUNCTION (S)

    std::string B_FuncLTRIM_S(const std::string& s)
    {
        std::size_t p = 0;
        while(p < s.size() && (s[p] == ' ' || s[p] == '\t')) ++p;
        return s.substr(p);
    }

    std::string B_FuncLTRIM_S(std::string&& s)
    {
        std::size_t p = 0;
        while(p < s.size() && (s[p] == ' ' || s[p] == '\t')) ++p;

        s.erase(0, p);
        return std::move(s);
    }
