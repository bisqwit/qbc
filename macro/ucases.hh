    std::string B_FuncUCASE_S(const std::string& s)
    {
        std::string result = s;
        for(char& c: result) c = char(std::toupper(static_cast<unsigned char>(c)));
        return result;
    }
