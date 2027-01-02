#include "util.hh"

#include <cctype>

namespace
{
    constexpr std::string_view blanks = " \t";

    std::string_view SkipLeading(std::string_view s, auto chars)
    {
        const auto first = s.find_first_not_of(chars);
        return first == s.npos ? std::string_view{} : s.substr(first);
    }
}

std::string RTrim(std::string_view s, char with)
{
    return std::string(s.substr(0, s.find_last_not_of(with) + 1));
}

std::string LTrim(std::string_view s, char with)
{
    return std::string(SkipLeading(s, with));
}

std::string RTrim(std::string_view s)
{
    return std::string(s.substr(0, s.find_last_not_of(blanks) + 1));
}

std::string LTrim(std::string_view s)
{
    return std::string(SkipLeading(s, blanks));
}

std::string Trim(std::string_view s)
{
    return RTrim(SkipLeading(s, blanks));
}

std::string LCase(std::string s)
{
    for(char& c: s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string UCase(std::string s)
{
    for(char& c: s) c = char(std::toupper(static_cast<unsigned char>(c)));
    return s;
}
