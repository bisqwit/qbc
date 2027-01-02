//$TOKEN        ENVIRON$
//$STR_FUNCTION (S)

#include <cstdlib> // getenv

    std::string B_FuncENVIRON_S(const std::string& key)
    {
        auto s = std::getenv(key.c_str());
        return s ? s : "";
    }


//$TOKEN        ENVIRON$
//$STR_FUNCTION (N)

#include <unistd.h> // environ

    std::string B_FuncENVIRON_S(int index) // Note: In QuickBASIC, the valid range for this parameter is 1-255.
    {
        if(index <= 0) B_ERROR_ARGS(5,index); // illegal function call
        auto p = environ;
        for(; index > 1 && *p; --index) ++p;
        return *p ? *p : "";
    }

//$TOKEN        ENVIRON
//$STATEMENT    S

#include <cstdlib>
#include "macro/error_from_errno.hh"

    void B_StmtENVIRON(std::string_view s)
    B_TRACE_BEGIN
    {
        // Input string format: varname=value
        // If value="" or ";", varname is deleted; otherwise new value assigned
        // If = is not found, or varname is empty, error 5
        auto eqsignpos = s.find('=');
        if(eqsignpos == 0 || eqsignpos == s.npos) B_ERROR(5);
        std::string_view var = s, value = s;
        var.remove_suffix(var.size()-eqsignpos);
        value.remove_prefix(eqsignpos+1);
        int err = (value.empty() || (value.size()==1 && value[0]==';'))
                    ? unsetenv(std::string(var).c_str())                               // not std::
                    : setenv(std::string(var).c_str(), std::string(value).c_str(), 1); // not std::
        if(err) B_ERROR_Errno();
    }
    B_TRACE_END(s)
