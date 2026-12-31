    // Parsed operations without a runtime backend. Evaluate arguments at
    // the call site and allow ON ERROR to handle the unavailable feature.
    template<typename... Args>
    [[noreturn]] int B_Unsupported(const Args&...)
    {
        B_ERROR(73);
    }
