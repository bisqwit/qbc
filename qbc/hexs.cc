#include "types.hh"
#include "error.hh"

#include <sstream>

const std::string B_FuncHEX_S(BAS_LNG  i)  { std::ostringstream s;  s << std::uppercase << std::hex << (long)i; return s.str(); }
const std::string B_FuncHEX_S(BAS_ULONG i) { std::ostringstream s;  s << std::uppercase << std::hex << (unsigned long)i; return s.str(); }

