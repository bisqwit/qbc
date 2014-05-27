#include "types.hh"
#include "error.hh"

#include <sstream>

const std::string B_FuncSTR_S(BAS_DBL d)   { std::ostringstream s;  s << ' ' << d; return s.str(); }
const std::string B_FuncSTR_S(BAS_LNG  i)  { return " " + std::to_string(i); }
const std::string B_FuncSTR_S(BAS_ULONG i) { return " " + std::to_string(i); }
