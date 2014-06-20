//$TOKEN        CVS
//$NUM_FUNCTION (S)

    BAS_SNG B_FuncCVS(const std::string& s)
    {
        if(s.size() < sizeof(float)) B_ERROR(5);
        return BAS_SNG( *(const float*) &s[0] );
    }
