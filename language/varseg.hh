//$TOKEN        VARSEG
//$NUM_FUNCTION (V)

    template<typename T>
    static inline BAS_ULONG B_FuncVARSEG(const T& t)
        { return (reinterpret_cast<std::size_t>(&t) >> 16) >> 16; }
    // ^ Downshift twice by 16 is done to avoid compiler warning
    //   on platforms where size_t is 32 bits.
