#include <typeinfo>
#include <cxxabi.h>

template<typename T>
const std::string typenameof(const T& t)
{
    if((const void*)&t == nullptr) return "(null)";
    const std::type_info& p = typeid(t);
    return "_Z" + std::string(p.name());
    /*
    char Buf[16384];size_t len=sizeof(Buf);int status=0;
    __cxxabiv1::__cxa_demangle(p.name(), Buf, &len, &status);
    return Buf;*/
}
