#include "macro/randseed.hh"

    void B_RANDOMIZE(int i) // Internal function
    {
        B_RandomSeed = (B_RandomSeed & ~0xFFFF00u) | ((i & 0xFFFF) << 8);
    }
