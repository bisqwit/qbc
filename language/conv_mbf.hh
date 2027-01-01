//$TOKEN        CVSMBF
//$NUM_FUNCTION (S)
//$WARNING      CVSMBF is not implemented (runtime error 73)

    BAS_SNG B_FuncCVSMBF(const std::string& s)
    {
        if(s.size() < sizeof(float)) B_ERROR_ARGS(5,s);
        // FIXME: CVSMBF is not implemented
        B_ERROR_ARGS(73,s);
        // Convert MBF into IEEE float
    }

//$TOKEN        CVDMBF
//$NUM_FUNCTION (S)
//$WARNING      CVDMBF is not implemented (runtime error 73)

    BAS_DBL B_FuncCVDMBF(const std::string& s)
    {
        if(s.size() < sizeof(double)) B_ERROR_ARGS(5,s);
        // FIXME: CVDMBF is not implemented
        B_ERROR_ARGS(73,s);
        // Convert MBF into IEEE double
    }

//$TOKEN        MKSMBF$
//$STR_FUNCTION (N)
//$WARNING      MKSMBF$ is not implemented (runtime error 73)

    std::string B_FuncMKSMBF_S(BAS_SNG v)
    {
        // FIXME: MKSMBF$ is not implemented
        B_ERROR_ARGS(73,v);
        // Convert IEEE float into Microsoft Binary Number
    }

//$TOKEN        MKDMBF$
//$STR_FUNCTION (N)
//$WARNING      MKDMBF$ is not implemented (runtime error 73)

    std::string B_FuncMKDMBF_S(BAS_DBL v)
    {
        // FIXME: MKDMBF$ is not implemented
        B_ERROR_ARGS(73,v);
        // Convert IEEE double into Microsoft Binary Number
    }
