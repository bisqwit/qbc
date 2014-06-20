//$TOKEN        VARPTR
//$NUM_FUNCTION (V)

    template<typename T>
    static inline BAS_ULONG B_FuncVARPTR(const T& t)
        { return reinterpret_cast<std::size_t>(&t) & 0xFFFFFFFFul; }
