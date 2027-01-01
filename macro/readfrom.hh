#include <cmath>
#include <cstdlib>
#include <limits>
    template<typename CharP>
    void SkipSpace(CharP& input)
    {
        for(;;)
            switch(*input)
            {
                case ' ':  case '\t':
                case '\v':
                case '\r': case '\n':
                    ++input;
                    break;
                default:
                    return;
            }
    }

    template<typename T, bool TrapErrors>
    void B_ReadGeneric(T& target, const char* input)
    {
        bool negative           = false;
        bool definitely_integer = false;
        unsigned integer_base   = 10;

        SkipSpace(input);

        if(*input == '-') { negative = true; ++input; }
        if(*input == '+') ++input;

        if(*input == '&' && (input[1] == 'H' || input[1] == 'h'))
            { integer_base = 16; definitely_integer = true; input += 2; }
        else if(*input == '&' && (input[1] == 'O' || input[1] == 'o'))
            { integer_base =  8; definitely_integer = true; input += 2; }
        else if(*input == '&' && (input[1] == 'B' || input[1] == 'b'))
            { integer_base =  2; definitely_integer = true; input += 2; }
        else if(*input == '0' && (input[1] == 'X' || input[1] == 'x'))
            { integer_base = 16; definitely_integer = true; input += 2; }
        else if(*input == '0' && (input[1] == 'B' || input[1] == 'b'))
            { integer_base =  2; definitely_integer = true; input += 2; }

        // A D exponent is decimal syntax only. Leave hexadecimal D alone.
        std::string normalized;
        if(!definitely_integer)
        {
            const char* p = input;
            while(*p >= '0' && *p <= '9') ++p;
            if(*p == '.')
            {
                ++p;
                while(*p >= '0' && *p <= '9') ++p;
            }
            if(*p == 'd' || *p == 'D')
            {
                normalized = input;
                normalized[p-input] = 'E';
                input = normalized.c_str();
            }
        }

        char* end;
        long double result;
        if(definitely_integer)
        {
            auto bits = std::strtoull(input, &end, integer_base);
            result = bits;
            if(*end == '%' || (!negative && *end != '&' && bits <= 0xffff))
                result = BAS_INT(bits);
            else if(*end == '&' || (!negative && bits <= 0xffffffffu))
                result = BAS_LNG(bits);
        }
        else
        {
            result = std::strtold(input, &end);
            if(*end == '%' || *end == '&')
            {
                auto bits = std::strtoull(input, nullptr, 10);
                result = *end == '%' ? BAS_INT(bits) : BAS_LNG(bits);
            }
        }
        if(end == input)
        {
            if(TrapErrors) B_ERROR(2);
            target = 0;
            return;
        }
        if(*end == '%' || *end == '&' || *end == '!' || *end == '#') ++end;
        SkipSpace(end);
        if(*end && TrapErrors) B_ERROR(2);
        if(negative) result = -result;
        if constexpr(std::is_integral_v<T>) result = std::nearbyint(result);
        if(!std::isfinite(result) || result < std::numeric_limits<T>::lowest()
                                  || result > std::numeric_limits<T>::max())
            B_ERROR(6);
        target = static_cast<T>(result);
    }
