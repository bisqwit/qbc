#include "types.hh"
#include "error.hh"

#include <sstream>

const std::string B_FuncOCT_S(BAS_LNG  i)  { std::ostringstream s;  s << std::uppercase << std::oct << (long)i; return s.str(); }
const std::string B_FuncOCT_S(BAS_ULONG i) { std::ostringstream s;  s << std::uppercase << std::oct << (unsigned long)i; return s.str(); }

