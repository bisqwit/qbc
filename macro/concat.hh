//$MACRO Concat
#include <string>
#include <string_view>
#include <utility>
#include <type_traits>

    // A concatenation owns its result. Reuse an intermediate string when
    // possible, but never append to a BASIC variable or a borrowed slice.
    template<class L, class R>
    std::string B_Concat(L&& lhs, R&& rhs)
    {
        if constexpr(std::is_same_v<L, std::string>)
        {
            lhs.append(rhs);
            return std::move(lhs);
        }
        else if constexpr(std::is_same_v<R, std::string>)
        {
            rhs.insert(0, lhs);
            return std::move(rhs);
        }
        else
        {
            std::string_view a = lhs, b = rhs;
            std::string result;
            result.reserve(a.size() + b.size());
            result.append(a);
            result.append(b);
            return result;
        }
    }
