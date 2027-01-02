#pragma once

#include <string>
#include <string_view>

std::string RTrim(std::string_view s, char with);
std::string LTrim(std::string_view s, char with);
std::string RTrim(std::string_view s);
std::string LTrim(std::string_view s);
std::string Trim(std::string_view s);
std::string LCase(std::string s);
std::string UCase(std::string s);
