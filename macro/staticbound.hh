//$TOKEN    LBOUND
    template<typename IntType>
    static inline IntType B_StaticBoundFunction(int which_index, const std::initializer_list<IntType>& bounds)
    {
        std::size_t i = which_index-1; // unsigned result
        if(i >= bounds.size()) [[unlikely]] B_ERROR_ARGS(9,which_index); // subscript out of range
        return bounds.begin()[i];
    }
