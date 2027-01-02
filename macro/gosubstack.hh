#include <vector>

    std::vector<void*> GosubStack;

    // GOSUB and RESUME share these two GNU label operations. Keep the
    // extension local so -pedantic still checks the surrounding program.
    #define B_LABEL_ADDRESS(label) (__extension__ &&label)
    #define B_INDIRECT_GOTO(target) __extension__ ({ goto *(target); })
