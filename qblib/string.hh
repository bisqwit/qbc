#ifndef bqtQBlibStringHH
#define bqtQBlibStringHH

#include <string>

class BAS_STR: public std::string
{
    // begin is zero-based here.
  //  void SetMid(long begin, long len, const BAS_STR& ref);
  //  void SetMid(long begin, const BAS_STR& ref);
  
public:
    BAS_STR() : std::string() { }
    BAS_STR(const char* p) : std::string(p) { }
    BAS_STR(const std::string& p) : std::string(p) { }
    BAS_STR(const BAS_STR& p) : std::string(p) { }
    BAS_STR(unsigned n, char c) : std::string(n, c) { }

    using std::string::operator=;
    /*
    ~BAS_STR()
    {
        fprintf(stderr, "BAS_STR (%s)destructs\n", c_str()); fflush(stderr);
    }
    */
};

#endif
