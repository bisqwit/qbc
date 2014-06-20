#include "macro/randseed.hh"

    BAS_SNG  B_FuncRND(int n = 1)
    {
        // n < 0     : generates a number corresponding that value
        // n > 0 or
        // n omitted : next number in sequence
        // n = 0     : returns last number generated
        if(n > 0)
        {
            // generate new
            B_RandomSeed = (B_RandomSeed * 214013 + 2531011) & 0x00FFFFFF;
        }
        else if(n < 0)
        {
            // reseed for n
            n += (n >> 24);
            B_RandomSeed = n & 0x00FFFFFF;
        }
        return B_RandomSeed / (float)(1 << 24);
    }
