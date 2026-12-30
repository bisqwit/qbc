#include <cmath>
#include <limits>
    class InputStreamBase
    {
    protected:
        bool InputError;
        bool GotEOL;
    public:
        InputStreamBase() {}
        virtual ~InputStreamBase() {}

        InputStreamBase(const InputStreamBase&) = delete;
        InputStreamBase& operator=(const InputStreamBase&) = delete;

        // LINE INPUT (console and file)
        virtual void ReadLine(std::string& target) = 0;

        // INPUT$  (console and file)
        virtual std::string Input_N(std::size_t n) = 0;

        // BeginInput() is called in the beginning of INPUT, but not LINE INPUT.
        // It resets status flags (InputError,GotEOL).
        // On consoles, it reads an entire line into a buffer.
        // On files,    it does not.
        virtual void BeginInput() = 0;

    protected:
        // InputChar() reads one character of input. If EOL, it returns -1 and sets GotEOL=true.
        // On consoles, it reads from the buffer. On files, it reads directly from the file.
        virtual int InputChar() = 0;

        // GotOverflow() is called by InputTo() when the number cannot fit in the variable.
        // On consoles, it sets InputError=true and prints the text "Overflow".
        // On files, it sets InputError=true and invokes ERROR 6.
        virtual void GotOverflow() = 0;
    public:
        /* In console input:
             At call of EndInputOkp, false is returned
             if any of the InputTos caused error or if
             line was not completely emptied by InputTos
           In file input:
             InputTo may span multiple lines, half-read
             line does not matter. EndInputOkp returns false
             only if an InputTo was unsatisfied.
         */

    public:
        // Numeric input
        template<typename T>
        typename std::enable_if<B_IsFloatType<T>::value || std::is_integral<T>::value,void>::type
        InputTo(T& target)
        {
            long double x = InputLong();
            if constexpr(std::is_integral<T>::value) x=std::nearbyint(x);
            if(!std::isfinite(x) || x<std::numeric_limits<T>::lowest() ||
               x>std::numeric_limits<T>::max()) { GotOverflow(); return; }
            target=static_cast<T>(x);
        }

        void InputTo(std::string& target);
        long double InputLong();

        /* FinishInput: Uses InputChar() to read characters until EOL is met.
         *              Sets InputError=true if non-whitespace is encountered.
         *              Returns InputError.
         */
        bool FinishInput();

        // EndInputOkp() is called at the end of input to check if the input was successful.
        virtual bool RequiresWholeLine() const { return true; }
        bool EndInputOkp()
        {
            // Console:
            //   Return false if InputTo failed.
            //   Return false if buffer is not empty.
            //   Return true otherwise.
            if(InputError) return false;
            return !RequiresWholeLine() || !FinishInput();
        }
    };
