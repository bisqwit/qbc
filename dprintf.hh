enum dprintf_type
{
    dp_rulecomego,
    dp_rulematch,
    dp_lexer,
    dp_lexer_important,
    dp_declare,
    dp_param_tracking
};
#define dprintf dbg_printf
void dprintf(dprintf_type, const char*fmt,...);
