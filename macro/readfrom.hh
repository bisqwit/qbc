#include <cmath>
#include <cstdlib>
#include <limits>
#include <charconv>
#include <cctype>

    template<typename T, bool TrapErrors>
    void B_ReadGeneric(T& target, std::string_view input)
    {
        bool negative           = false;
        bool definitely_integer = false;
        int  integer_base       = 10;

        auto SkipSpace = [&](std::string_view& what)
        {
            auto p = what.find_first_not_of(" \t\v\r\f\n");
            what.remove_prefix(p == what.npos ? what.size() : p);
        };

        SkipSpace(input);

        if(input.starts_with('-')) { negative = true; input.remove_prefix(1); }
        if(input.starts_with('+')) { input.remove_prefix(1); }

        if(input.size() >= 2)
        {
            #define CH2(a,b)  (((unsigned char)(a))*0x100+((unsigned char)(b)))
            switch(CH2(input[0], input[1]))
            {
                case CH2('&','H'): case CH2('&','h'):
                    integer_base = 16; definitely_integer = true; input.remove_prefix(2); break;
                case CH2('&','O'): case CH2('&','o'):
                    integer_base =  8; definitely_integer = true; input.remove_prefix(2); break;
                case CH2('&','B'): case CH2('&','b'):
                    integer_base =  2; definitely_integer = true; input.remove_prefix(2); break;
                case CH2('0','X'): case CH2('0','x'):
                    integer_base = 16; definitely_integer = true; input.remove_prefix(2); break;
                case CH2('0','B'): case CH2('0','b'):
                    integer_base =  2; definitely_integer = true; input.remove_prefix(2); break;
            }
            #undef CH2
        }

        // A D exponent is decimal syntax only. Leave hexadecimal D alone.
        std::string normalized;
        if(!definitely_integer)
        {
            std::string_view tail = input; // scan a copy, so input stays put
            auto SkipDigits = [&]()
            {
                auto p = tail.find_first_not_of("0123456789");
                tail.remove_prefix(p == tail.npos ? tail.size() : p);
            };
            SkipDigits();
            if(tail.starts_with('.')) { tail.remove_prefix(1); SkipDigits(); }
            if(tail.starts_with('d') || tail.starts_with('D'))
            {
                normalized = input;
                normalized[input.size() - tail.size()] = 'E';
                input = normalized;
            }
        }

        // Like strto*, the number itself may be preceded by whitespace and a sign.
        // std::from_chars accepts neither whitespace nor '+'.
        std::string_view number = input;
        SkipSpace(number);
        bool inner_minus = number.starts_with('-');
        if(inner_minus || number.starts_with('+')) number.remove_prefix(1);
        const char* const first = number.data();
        const char* const last  = first + number.size();

        // strtoull (base 16) and strtold accept a "0x" prefix; from_chars does not.
        auto HasHexPrefix = [&]()
        {
            return last - first > 2 && first[0] == '0' && (first[1] == 'x' || first[1] == 'X')
                && std::isxdigit(static_cast<unsigned char>(first[2]));
        };

        // Same results as strtoull: 0 if no digits, saturates on overflow.
        auto ParseUnsigned = [&](int base, const char*& end)
        {
            unsigned long long bits = 0;
            auto [ptr, ec] = std::from_chars(first + (base == 16 && HasHexPrefix() ? 2 : 0), last, bits, base);
            end = ptr;
            if(ec == std::errc::result_out_of_range)
                return std::numeric_limits<unsigned long long>::max();
            return inner_minus ? -bits : bits;
        };

        const char* end = first;
        long double result = 0;
        bool parsed = false;
        if(definitely_integer)
        {
            auto bits = ParseUnsigned(integer_base, end);
            parsed = end != first;
            char next = end != last ? *end : '\0';
            result = bits;
            if(next == '%' || (!negative && next != '&' && bits <= 0xffff))
                result = BAS_INT(bits);
            else if(next == '&' || (!negative && bits <= 0xffffffffu))
                result = BAS_LNG(bits);
        }
        else if(!number.starts_with('-') && !number.starts_with('+')) // reject a second inner sign
        {
            const bool hex = HasHexPrefix(); // reachable as in "- 0x1F"
            auto [ptr, ec] = hex ? std::from_chars(first + 2, last, result, std::chars_format::hex)
                                 : std::from_chars(first, last, result);
            end = ptr;
            parsed = ec != std::errc::invalid_argument;
            // from_chars leaves result untouched when out of range;
            // strtold tells overflow (infinity) apart from underflow.
            if(ec == std::errc::result_out_of_range)
                result = std::strtold(std::string(first, ptr).c_str(), nullptr);
            if(inner_minus) result = -result;

            if(end != last && (*end == '%' || *end == '&'))
            {
                const char* unused;
                auto bits = ParseUnsigned(10, unused);
                result = *end == '%' ? BAS_INT(bits) : BAS_LNG(bits);
            }
        }
        if(!parsed)
        {
            if(TrapErrors) B_ERROR(2);
            target = 0;
            return;
        }
        input.remove_prefix(end - input.data());
        if(input.starts_with('%') || input.starts_with('&')
        || input.starts_with('!') || input.starts_with('#')) input.remove_prefix(1);
        SkipSpace(input);

        if(!input.empty() && TrapErrors) B_ERROR(2);
        if(negative) result = -result;
        if constexpr(std::is_integral_v<T>) result = std::nearbyint(result);
        if(!std::isfinite(result) || result < std::numeric_limits<T>::lowest()
                                  || result > std::numeric_limits<T>::max())
            B_ERROR(6);

        target = static_cast<T>(result);
    }
