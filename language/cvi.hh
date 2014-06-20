//$TOKEN        CVI
//$NUM_FUNCTION (S)

    BAS_INT B_FuncCVI(const std::string& s)
    {
        if(s.size() < 2) B_ERROR(5);
        BAS_UINT result = BAS_UINT(BAS_UBYTE(s[0]))
        result         |= (BAS_UINT(BAS_UBYTE(s[1])) << 8);
        // automatic conversion to signed
        return result;
    }
