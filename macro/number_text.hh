#include <sstream>
#include <limits>
#include <locale>
#include <type_traits>

} // Match the external linkage of the definition in bittypes.hh.
template<class T, unsigned N> class B_BIT;
namespace {

    // Shared digits for PRINT, STR$ and WRITE. The caller supplies padding.
    template<class T> std::string B_NumberText(T value)
    {
        if constexpr(std::is_integral_v<T>)
            return std::to_string(value);
        else
        {
            std::ostringstream s;
            s.imbue(std::locale::classic());
            s.precision(std::is_same_v<T, float> ? 7 : std::numeric_limits<T>::digits10);
            s << std::uppercase << value;
            std::string text = s.str();
            const auto start = text.front() == '-' ? 1u : 0u;
            if(text.compare(start,2,"0.") == 0) text.erase(start,1);
            return text;
        }
    }

    // _BIT has both integer and boolean conversions. Select its storage
    // type explicitly, before stream overload resolution or string quoting.
    template<class T> constexpr bool B_OutputNumeric = std::is_arithmetic_v<T>;
    template<class T, unsigned N> constexpr bool B_OutputNumeric<B_BIT<T,N>> = true;

    template<class T, unsigned N>
    std::string B_NumberText(const B_BIT<T,N>& value)
    {
        return B_NumberText(static_cast<T>(value));
    }

    template<class T> std::string B_SignedText(T value)
    {
        auto text = B_NumberText(value);
        if(text.front() != '-') text.insert(0,1,' ');
        return text;
    }
