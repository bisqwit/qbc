#ifndef bqtDprintfHH
#define bqtDprintfHH

#include "tristate"
#include "format.hh"

extern tristate AllowColors;
extern unsigned DiagnosticErrorCount;

enum dprintf_type
{
    dp_rulecomego,
    dp_rulematch,
    dp_lexer,
    dp_lexer_important,
    dp_declare,
    dp_param_tracking,
    dp_warnings,
    dp_errors
};
#define dprintf dbg_printf

template<typename... T>
void dprintf(dprintf_type type, std::format_string<T...> format, T&& ...args)
{
    dprintf(type, std::format(format, std::forward<T>(args)...).c_str());
}

void dprintf(dprintf_type type, const char* message);

#endif
