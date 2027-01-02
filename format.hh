#pragma once

#include <algorithm>
#include <cstddef>
#include <format>
#include <string_view>
#include <utility>

namespace qbc
{
    // Keep the literal available during format_string's compile-time check,
    // when the argument types become known at the call site.
    template<std::size_t N>
    struct FormatLiteral
    {
        char text[N];
        consteval FormatLiteral(const char (&value)[N])
        {
            std::ranges::copy(value, text);
        }
    };
}

template<qbc::FormatLiteral fmt>
consteval auto operator""_f()
{
    return []<class... Args>(Args&&... args)
    {
        return std::format(std::string_view(fmt.text, sizeof(fmt.text)-1),
                           std::forward<Args>(args)...);
    };
}
