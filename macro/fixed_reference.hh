//$MACRO FixedReference
#include "macro/fixed_string.hh"
#include <string>

    // A variable-length STRING parameter may change size. Copy it back
    // at the end of the call, including when a BASIC error unwinds it.
    template<std::size_t N>
    struct B_FixedReference
    {
        B_FixedString<N>& value;
        std::string buffer{std::string_view(value)};
        std::string& get() noexcept { return buffer; }
        ~B_FixedReference() { value = buffer; }
    };
    template<std::size_t N>
    B_FixedReference(B_FixedString<N>&) -> B_FixedReference<N>;
