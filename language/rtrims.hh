//$TOKEN        RTRIM$
//$STR_FUNCTION (S)

    std::string B_FuncRTRIM_S(const std::string& s)
    {
        std::size_t q = s.size();
        while(q > 0 && (s[q-1]==' ' || s[q-1]=='\t')) --q;
        return s.substr(0, q);
    }

    std::string B_FuncRTRIM_S(std::string&& s)
    {
        std::size_t q = s.size();
        while(q > 0 && (s[q-1]==' ' || s[q-1]=='\t')) --q;
        s.erase(q);
        return std::move(s);
    }
