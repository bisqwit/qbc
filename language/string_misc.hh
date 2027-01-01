//$TOKEN        LSET
//$STATEMENT    V=S

    void B_StmtLSET(std::string& result, const std::string& input)
    {
        std::size_t copy_length = std::min( result.size(), input.size() );
        std::size_t pad_length  = result.size();

        result.replace(0, copy_length, input, 0, copy_length);
        result.replace(copy_length, pad_length-copy_length, pad_length-copy_length, ' ');
    }

//$TOKEN        RSET
//$STATEMENT    V=S

    void B_StmtRSET(std::string& result, const std::string& input)
    {
        std::size_t copy_length = std::min( result.size(), input.size() );
        std::size_t pad_length  = result.size();

        result.replace(pad_length-copy_length, copy_length, input, 0, copy_length);
        result.replace(0, pad_length-copy_length, pad_length-copy_length, ' ');
    }

//$TOKEN        LEFT$
//$STR_FUNCTION (S,N)

    std::string B_FuncLEFT_S(const std::string& s, long count)
    {
        if(count < 0) B_ERROR_ARGS(5,s,count);
        if((std::size_t)count >= s.size()) return s;
        return s.substr(0, count);
    }

    std::string B_FuncLEFT_S(std::string&& s, long count)
    {
        if(count < 0) B_ERROR_ARGS(5,s,count);
        if((std::size_t)count < s.size())
            s.erase(count);
        return std::move(s);
    }

//$TOKEN        RIGHT$
//$STR_FUNCTION (S,N)

    std::string B_FuncRIGHT_S(const std::string& s, long count)
    {
        if(count < 0) B_ERROR_ARGS(5,s,count);
        if((std::size_t)count >= s.size()) return s;
        return s.substr(s.size()-count, count);
    }

    std::string B_FuncRIGHT_S(std::string&& s, long count)
    {
        if(count < 0) B_ERROR_ARGS(5,s,count);
        if((std::size_t)count < s.size())
            s.erase(0, s.size()-count);
        return std::move(s);
    }

//$TOKEN        MID$
//$STATEMENT    (V,N,N)=S

#include <algorithm>

    void B_StmtMID_S(std::string& target, int offset, int number, const std::string& input)
    {
        if(offset < 1 || std::size_t(offset) > target.size() || number < 0) B_ERROR_ARGS(5,target,offset,number,input);
        const std::size_t offs = offset-1;
        const auto count = std::min({std::size_t(number), target.size()-offs, input.size()});
        target.replace(offs, count, input, 0, count);
    }

//$TOKEN        MID$
//$STATEMENT    (V,N)=S

#include <algorithm>

    void B_StmtMID_S(std::string& target, int offset, const std::string& input)
    {
        if(offset < 1 || std::size_t(offset) > target.size()) B_ERROR_ARGS(5,target,offset,input);
        const std::size_t offs = offset-1;
        const auto count = std::min(target.size()-offs, input.size());
        target.replace(offs, count, input, 0, count);
    }

//$TOKEN        MID$
//$STR_FUNCTION (S,N,N)

    std::string B_FuncMID_S(const std::string& s, int pos, int count)
    {
        if(pos <= 0 || count < 0) B_ERROR_ARGS(5,s,pos,count);
        std::size_t p = pos-1;
        if(p >= s.size()) return {};
        return s.substr(p, count);
    }

    std::string B_FuncMID_S(std::string&& s, int pos, int count)
    {
        if(pos <= 0 || count < 0) B_ERROR_ARGS(5,s,pos,count);
        std::size_t p = pos-1;
        if(p >= s.size()) return {};
        if(std::size_t(count) < s.size()-p) s.erase(p+count);
        s.erase(0, p);
        return std::move(s);
    }

//$TOKEN        MID$
//$STR_FUNCTION (S,N)

    std::string B_FuncMID_S(const std::string& s, int pos)
    {
        if(pos <= 0) B_ERROR_ARGS(5,s,pos);
        std::size_t p = pos-1;
        if(p >= s.size()) return {};
        return s.substr(p);
    }

    std::string B_FuncMID_S(std::string&& s, int pos)
    {
        if(pos <= 0) B_ERROR_ARGS(5,s,pos);
        std::size_t p = pos-1;
        s.erase(0, p);
        return std::move(s);
    }

//$TOKEN        LTRIM$
//$STR_FUNCTION (S)

    std::string B_FuncLTRIM_S(const std::string& s)
    {
        std::size_t p = 0;
        while(p < s.size() && (s[p] == ' ' || s[p] == '\t')) ++p;
        return s.substr(p);
    }

    std::string B_FuncLTRIM_S(std::string&& s)
    {
        std::size_t p = 0;
        while(p < s.size() && (s[p] == ' ' || s[p] == '\t')) ++p;

        s.erase(0, p);
        return std::move(s);
    }

//$TOKEN        RTRIM$
//$STR_FUNCTION (S)

    std::string B_FuncRTRIM_S(const std::string& s)
    {
        std::size_t q = s.size();
        while(q > 0 && (s[q-1]==' ' || s[q-1]=='\t')) --q;
        return s.substr(0, q);
    }

    std::string B_FuncRTRIM_S(std::string&& s)
    {
        std::size_t q = s.size();
        while(q > 0 && (s[q-1]==' ' || s[q-1]=='\t')) --q;
        s.erase(q);
        return std::move(s);
    }

//$TOKEN        CHR$
//$STR_FUNCTION (N)

    std::string B_FuncCHR_S(long n) __attribute__((regparm(2)));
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

    BAS_UBYTE B_FuncASC(const std::string& s)
    {
        if(s.empty()) B_ERROR_ARGS(5,s); // illegal function call
        return (unsigned char) s[0];
    }

//$TOKEN        LCASE$
//$STR_FUNCTION (S)

#include <cctype>

    std::string B_FuncLCASE_S(const std::string& s)
    {
        std::string result = s;
        for(char& c: result) c = std::tolower(c);
        return result;
    }

    std::string B_FuncLCASE_S(std::string&& s)
    {
        for(char& c: s) c = std::tolower(c);
        return std::move(s);
    }

//$TOKEN        UCASE$
//$STR_FUNCTION (S)

#include <cctype>
#include "macro/ucases.hh"

    std::string B_FuncUCASE_S(std::string&& s)
    {
        for(char& c: s) c = std::toupper(c);
        return std::move(s);
    }
