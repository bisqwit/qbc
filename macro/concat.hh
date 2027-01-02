//$MACRO Concat
#include <array>
#include <concepts>
#include <cstring>
#include <functional>
#include <string>
#include <string_view>
#include <utility>

    // Only temporaries and an explicitly moved assignment target may be
    // consumed. Ordinary lvalues can still be needed by the BASIC program.
    template<std::convertible_to<std::string_view>... T>
    std::string B_Concat(T&&... args)
    {
        const std::array<std::string_view, sizeof...(T)> parts{std::string_view(args)...};
        auto candidate = []<class U>(U&& arg) -> std::string*
        {
            if constexpr(std::same_as<U, std::string>) return &arg;
            else return nullptr;
        };
        const std::array<std::string*, sizeof...(T)> buffers{candidate(std::forward<T>(args))...};
        std::string fresh;
        std::string* reuse = nullptr;
        std::size_t index = 0, offset = 0, total = 0;
        for(std::size_t i = 0; i < parts.size(); ++i)
        {
            if(buffers[i] && (!reuse || buffers[i]->capacity() > reuse->capacity()))
            {
                reuse = buffers[i];
                index = i;
                offset = total;
            }
            if(parts[i].size() > fresh.max_size() - total) B_ERROR(7);
            total += parts[i].size();
        }

        // A second operand can be the same variable or a slice of it.
        // Growing or shifting its buffer would invalidate that operand.
        if(reuse)
        {
            const auto first = reuse->data(), last = first + reuse->size();
            for(std::size_t i = 0; i < parts.size(); ++i)
            {
                auto p = parts[i].data();
                if(i != index && !parts[i].empty()
                   && !std::less<>{}(p, first) && std::less<>{}(p, last))
                {
                    reuse = nullptr;
                    break;
                }
            }
        }

        auto& result = reuse ? *reuse : fresh;
        result.resize_and_overwrite(total, [&](char* out, std::size_t) noexcept
        {
            // resize_and_overwrite preserves the original prefix, even
            // after reallocation. Shift it once before filling the gaps.
            if(reuse && offset) std::memmove(out + offset, out, parts[index].size());
            for(std::size_t i = 0; i < parts.size(); ++i)
            {
                auto size = parts[i].size();
                if(size && (!reuse || i != index)) std::memcpy(out, parts[i].data(), size);
                out += size;
            }
            return total;
        });
        if(reuse) fresh = std::move(*reuse);
        return fresh;
    }
