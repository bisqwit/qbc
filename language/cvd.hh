//$TOKEN        CVD
//$NUM_FUNCTION (S)

    BAS_DBL B_FuncCVD(const std::string& s)
    {
        if(s.size() < sizeof(double)) B_ERROR(5);
        return BAS_DBL( *(const double*) &s[0] );
    }
