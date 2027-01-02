//$TOKEN        LSET
//$STATEMENT    V=S

    void B_StmtLSET(std::string& result, std::string_view input)
    {
        std::size_t copy_length = std::min( result.size(), input.size() );
        std::size_t pad_length  = result.size();

        result.replace(0, copy_length, input, 0, copy_length);
        result.replace(copy_length, pad_length-copy_length, pad_length-copy_length, ' ');
    }

//$TOKEN        RSET
//$STATEMENT    V=S

    void B_StmtRSET(std::string& result, std::string_view input)
    {
        std::size_t copy_length = std::min( result.size(), input.size() );
        std::size_t pad_length  = result.size();

        result.replace(pad_length-copy_length, copy_length, input, 0, copy_length);
        result.replace(0, pad_length-copy_length, pad_length-copy_length, ' ');
    }

//$TOKEN        LEFT$
//$STR_FUNCTION (S,N)

#include "macro/lefts.hh"

//$TOKEN        RIGHT$
//$STR_FUNCTION (S,N)

#include "macro/rights.hh"

//$TOKEN        MID$
//$STATEMENT    (V,N,N)=S

#include "macro/mid_stmt.hh"

//$TOKEN        MID$
//$STATEMENT    (V,N)=S

#include "macro/mid_stmt.hh"

    inline void B_StmtMID_S(std::string& target, int offset, std::string_view input)
        { B_StmtMID_S(target, offset, std::nullopt, input); }

//$TOKEN        MID$
//$STR_FUNCTION (S,N?,o)

#include "macro/mids.hh"

//$TOKEN        LTRIM$
//$STR_FUNCTION (S)

#include "macro/rights.hh"

    auto B_FuncLTRIM_S(std::string_view s)
    {
        auto p = s.find_first_not_of(" \t");
        return B_FuncRIGHT_S(s, B_FuncLEN(s) - (p != s.npos ? p : 0));
    }

//$TOKEN        RTRIM$
//$STR_FUNCTION (S)

#include "macro/lefts.hh"

    std::string_view B_FuncRTRIM_S(std::string_view s)
    {
        auto p = s.find_last_not_of(" \t");
        return B_FuncLEFT_S(s, p != s.npos ? p : 0);
    }

//$TOKEN        CHR$
//$STR_FUNCTION (N)

    std::string B_FuncCHR_S(long n)
    {
        if(n < 0 || n > 255) B_ERROR_ARGS(5,n); // illegal function call"
        return std::string( std::size_t(1), char(n) );
    }

//$TOKEN        ASC
//$STATEMENT    (V,N)=N

    void B_StmtASC(std::string& s, int offset, int n) // MID$(s, offset, 1) = CHR$(value) (qb64 extension)
    {
        std::size_t p = offset-1; // produces unsigned
        if(p >= s.size()) B_ERROR_ARGS(5,s,offset,n); // illegal function call
        if(n < 0 || n > 255) B_ERROR_ARGS(5,s,offset,n); // illegal function call
        s[p] = (char)n;
    }

//$TOKEN        ASC
//$NUM_FUNCTION (S)

    inline BAS_UBYTE B_FuncASC(std::string_view s)
    {
        if(s.empty()) B_ERROR_ARGS(5,s); // illegal function call
        return (unsigned char) s[0];
    }

//$TOKEN        LCASE$
//$STR_FUNCTION (S)

#include <cctype>

    std::string B_FuncLCASE_S(std::string s)
    {
        for(char& c: s) c = char(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

//$TOKEN        UCASE$
//$STR_FUNCTION (S)

#include "macro/ucases.hh"
