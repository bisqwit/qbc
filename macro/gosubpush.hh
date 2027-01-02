#include "macro/gosubstack.hh"

    inline void B_GOSUB_Push(void* label) { GosubStack.push_back(label); }
