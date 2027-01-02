//$TOKEN        CVS
//$NUM_FUNCTION (S)

#include <cstring>

    BAS_SNG B_FuncCVS(std::string_view s)
    {
        if(s.size() < sizeof(float)) B_ERROR_ARGS(5,s);
        float result;
        std::memcpy(&result, s.data(), sizeof(result));
        return result;
    }

//$TOKEN        CVD
//$NUM_FUNCTION (S)

#include <cstring>

    BAS_DBL B_FuncCVD(std::string_view s)
    {
        if(s.size() < sizeof(double)) B_ERROR_ARGS(5,s);
        double result;
        std::memcpy(&result, s.data(), sizeof(result));
        return result;
    }

//$TOKEN        MKS$
//$STR_FUNCTION (N)

    std::string B_FuncMKS_S(BAS_SNG v)
    {
        return std::string( reinterpret_cast<const char*>(&v),
                            reinterpret_cast<const char*>(&v) + sizeof(v) );
    }

//$TOKEN        MKD$
//$STR_FUNCTION (N)

    std::string B_FuncMKD_S(BAS_DBL v)
    {
        return std::string( reinterpret_cast<const char*>(&v),
                            reinterpret_cast<const char*>(&v) + sizeof(v) );
    }
