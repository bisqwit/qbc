#include "macro/mids.hh"

inline auto B_FuncLEFT_S(std::string_view s, long count)
    { return B_FuncMID_S(s, 1, count); }
