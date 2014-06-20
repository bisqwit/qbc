//$TOKEN        CVL
//$NUM_FUNCTION (S)

    BAS_LNG B_FuncCVL(const std::string& s)
    {
        if(s.size() < 4) B_ERROR(5);
        BAS_ULONG result = BAS_ULONG(BAS_UBYTE(s[0]))
        result         |= (BAS_ULONG(BAS_UBYTE(s[1])) << 8);
        result         |= (BAS_ULONG(BAS_UBYTE(s[2])) <<16);
        result         |= (BAS_ULONG(BAS_UBYTE(s[3])) <<24);
        // automatic conversion to signed
        return result;
    }
