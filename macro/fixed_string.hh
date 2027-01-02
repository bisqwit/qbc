//$TOKEN MID$
#include <string_view>
#include <algorithm>

    // Keep the storage compatible with the runtime's string reference APIs.
    template<std::size_t N>
    class B_FixedString
    {
        char data[N];
    public:
        B_FixedString() { std::fill_n(data, N, ' '); }
        B_FixedString(std::string_view value)
        {
            std::size_t take = std::min(N, value.size());
            std::copy_n(value.data(), take, data);
            std::fill_n(data+take, N-take, ' ');
        }
        B_FixedString& operator=(std::string_view value) { return *this = B_FixedString<N>(value); }
        void clear()                                     { std::fill_n(data, N, ' '); }

        operator std::string_view() const
        {
            return std::string_view(data, data+N);
        }
        operator std::string() const
        {
            return std::string(data, data+N);
        }
    };

    // A SUB accepting a variable-length STRING can change its argument's
    // length. Restore the actual argument's width on return, even on RESUME.
    template<std::size_t N>
    struct B_FixedReference
    {
        B_FixedString<N>& value;
        std::string& get() const { return value; }
        ~B_FixedReference() { value.resize(N, ' '); }
    };
    template<std::size_t N>
    B_FixedReference(B_FixedString<N>&) -> B_FixedReference<N>;
