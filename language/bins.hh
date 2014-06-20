//$TOKEN        _BIN$
//$STR_FUNCTION (N)

    const std::string B_Func_BIN_S(BAS_UOFFS i)
    {
        std::string result;
        do {
            result.insert(std::size_t(0), std::size_t(1), char('0' + (i&1)));
            i >>= 1;
        } while(i);
        return result;
    }
    const std::string B_Func_BIN_S(BAS_OFFS  i)
    {
        if(i < 0) return "-" + B_Func_BIN_S( BAS_UOFFS(-i) );
        return B_Func_BIN_S( BAS_ULONG(i) );
    }
    std::string B_Func_BIN_S(BAS_UINT i)  { return B_Func_BIN_S(BAS_UOFFS(i)); }
    std::string B_Func_BIN_S(BAS_UBYTE i) { return B_Func_BIN_S(BAS_UOFFS(i)); }
    std::string B_Func_BIN_S(BAS_ULONG i) { return B_Func_BIN_S(BAS_UOFFS(i)); }
    std::string B_Func_BIN_S(BAS_INT i)   { return B_Func_BIN_S(BAS_OFFS(i)); }
    std::string B_Func_BIN_S(BAS_BYTE i)  { return B_Func_BIN_S(BAS_OFFS(i)); }
    std::string B_Func_BIN_S(BAS_LNG i)   { return B_Func_BIN_S(BAS_OFFS(i)); }

    template<typename T>
    typename std::enable_if<B_IsFloatType<T>::value, std::string>::type
             B_Func_BIN_S(T n)
    {
        return B_Func_BIN_S( BAS_OFFS(std::round(n)) );
    }
