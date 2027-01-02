//$TOKEN        LSET
//$STATEMENT    V=S

#include "macro/writable_string.hh"
#include <algorithm>
#include <cstring>

    template<B_WritableString String>
    void B_StmtLSET(String& result, std::string_view input)
    {
        const auto count = std::min(result.size(), input.size());
        const auto pad = result.size() - count;
        if(count) std::memmove(result.data(), input.data(), count);
        std::fill_n(result.data() + count, pad, ' ');
    }

//$TOKEN        RSET
//$STATEMENT    V=S

#include "macro/writable_string.hh"
#include <algorithm>
#include <cstring>

    template<B_WritableString String>
    void B_StmtRSET(String& result, std::string_view input)
    {
        const auto count = std::min(result.size(), input.size());
        const auto pad = result.size() - count;
        if(count) std::memmove(result.data() + pad, input.data(), count);
        std::fill_n(result.data(), pad, ' ');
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

    template<B_WritableString String>
    inline void B_StmtMID_S(String& target, int offset, std::string_view input)
        { B_StmtMID_S(target, offset, std::nullopt, input); }

//$TOKEN        MID$
//$STR_FUNCTION (S,N?,o)

#include "macro/mids.hh"

//$TOKEN        LTRIM$
//$STR_FUNCTION (S)

    std::string_view B_FuncLTRIM_S(std::string_view s)
    {
        const auto p = s.find_first_not_of(" \t");
        return p == s.npos ? std::string_view{} : s.substr(p);
    }

//$TOKEN        RTRIM$
//$STR_FUNCTION (S)

    std::string_view B_FuncRTRIM_S(std::string_view s)
    {
        return s.substr(0, s.find_last_not_of(" \t") + 1);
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

#include "macro/writable_string.hh"

    template<B_WritableString String>
    void B_StmtASC(String& s, int offset, int n) // MID$(s, offset, 1) = CHR$(value) (qb64 extension)
    {
        std::size_t p = offset-1; // produces unsigned
        if(p >= s.size()) B_ERROR_ARGS(5,s,offset,n); // illegal function call
        if(n < 0 || n > 255) B_ERROR_ARGS(5,s,offset,n); // illegal function call
        s.data()[p] = char(n);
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
