//$MACRO FixedString
#include <string_view>
#include <algorithm>
#include <cstring>

} // Match the external linkage of BASIC records containing fixed fields.

    // Keep exactly N bytes, including trailing spaces and embedded NULs.
    template<std::size_t N>
    class B_FixedString
    {
        char bytes[N];
    public:
        B_FixedString() { clear(); }
        B_FixedString(std::string_view value) { *this = value; }
        B_FixedString& operator=(std::string_view value) noexcept
        {
            // The input can be a slice of this same variable.
            const auto take = std::min(N, value.size());
            if(take) std::memmove(bytes, value.data(), take);
            std::fill_n(bytes+take, N-take, ' ');
            return *this;
        }

        void clear() noexcept { std::fill_n(bytes, N, ' '); }
        static constexpr std::size_t size() noexcept { return N; }
        auto data(this auto& self) noexcept { return self.bytes; }
        operator std::string_view() const noexcept { return {bytes, N}; }
    };

namespace {
