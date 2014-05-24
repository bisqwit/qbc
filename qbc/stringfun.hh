#ifndef bqtQBlibStringFunHH
#define bqtQBlibStringFunHH

#include <string>

const std::string RTrim(const std::string& b, char with);
const std::string LTrim(const std::string& b, char with);
const std::string LTrim(const std::string& s);
const std::string RTrim(const std::string& s);
const std::string LCase(const std::string& s);
const std::string UCase(const std::string& s);
const std::string Trim(const std::string& s);

void B_StmtLSET(std::string& result, const std::string& input);
void B_StmtRSET(std::string& result, const std::string& input);

void B_StmtMID_S(std::string& target, int offset, int number, const std::string& input);

#endif
