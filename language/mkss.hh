//$TOKEN        MKS$
//$STR_FUNCTION (N)

    std::string B_FuncMKS_S(BAS_SNG v)
    {
        return std::string( reinterpret_cast<const char*>(&v),
                            reinterpret_cast<const char*>(&v) + sizeof(v) );
    }
