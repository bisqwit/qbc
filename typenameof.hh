#pragma once

#include <string>
#include <typeinfo>

#if defined(__GNUC__) && 0
# include <cxxabi.h>
#endif

template<typename T>
const std::string typenameof(const T& t)
{
    std::string result = typeid(t).name();
#if defined(__GNUC__) && 0
    char Buf[16384];
    std::size_t len = sizeof(Buf);
    int status=0;
    __cxxabiv1::__cxa_demangle(p.name(), Buf, &len, &status);
    return Buf;
#endif
    return "Z" + result;
}
