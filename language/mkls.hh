//$TOKEN        MKL$
//$STR_FUNCTION (N)

    std::string B_FuncMKL_S(BAS_LNG v)
    {
        BAS_ULONG vv = v;
        char Buf[4] = { char(vv & 0xFF),
                        char((vv >> 8) & 0xFF),
                        char((vv >> 16) & 0xFF),
                        char((vv >> 24) & 0xFF) };
        return std::string(Buf, Buf+4);
    }
