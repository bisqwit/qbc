#include <cmath>
#include <limits>
#include <string>
#include <string_view>
#include <type_traits>

    // A standard INPUT parses one response. INPUT # may consume successive
    // records and must leave the next field for the next statement.
    class InputStreamBase
    {
    protected:
        const bool numbered;
        bool failed = false;
        bool at_end = false;
        explicit InputStreamBase(bool file) : numbered(file) {}
        virtual int Next() = 0;
        virtual void PutBack(int ch) = 0;
        std::string Field(bool numeric);
        long double Number();
    public:
        virtual ~InputStreamBase() = default;
        bool EndInputOkp() const { return !failed && (numbered || at_end); }
        void BeginInput() { failed = at_end = false; }

        template<typename String> requires (std::is_convertible_v<const String&, std::string_view>
                                        && !std::is_same_v<std::decay_t<String>, std::string_view>)
        void InputTo(String& value) { value = Field(false); }

        template<typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
        void InputTo(T& value)
        {
            long double n = Number();
            if(failed) return;
            if constexpr(std::is_integral_v<T>) n = std::nearbyint(n);
            if(!std::isfinite(n) || n < std::numeric_limits<T>::lowest()
                                 || n > std::numeric_limits<T>::max())
            {
                if(numbered) B_ERROR(6);
                failed = true;
                return;
            }
            value = static_cast<T>(n);
        }
    };
