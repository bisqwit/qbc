#include "macro/mids.hh"
#include "macro/len.hh"

inline auto B_FuncRIGHT_S(std::string_view s, long count)
    { auto len = B_FuncLEN(s);
      if(count > len) count = len;
      return B_FuncMID_S(s, 1+len-count, count); }
