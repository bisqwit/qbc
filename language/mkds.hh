//$TOKEN        MKD$
//$STR_FUNCTION (N)

    std::string B_FuncMKD_S(BAS_DBL v)
    {
        return std::string( reinterpret_cast<const char*>(&v),
                            reinterpret_cast<const char*>(&v) + sizeof(v) );
    }
