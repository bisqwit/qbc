//$TOKEN        MKI$
//$STR_FUNCTION (N)

    std::string B_FuncMKI_S(BAS_INT v)
    {
        BAS_UINT vv = v;
        char Buf[2] = { char(vv & 0xFF), char((vv >> 8) & 0xFF) };
        return std::string(Buf, Buf+2);
    }
