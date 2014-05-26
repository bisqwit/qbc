#ifndef bqtQBlibDataHH
#define bqtQBlibDataHH

#include <cstddef>

void B_RESTORE(std::size_t n);

template<typename T>
void B_READ(T& target, const char*const* table, std::size_t table_size);

template<std::size_t size, const char* const (&table)[size], typename T>
void B_READ(T& target)
{
    B_READ(target, table, size);
}


template<typename T, bool FloatType, bool UnsignedType, unsigned long long minvalue, unsigned long long maxvalue>
void B_ReadGeneric(T& target, const char* input);



#endif
