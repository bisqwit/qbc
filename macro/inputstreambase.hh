    class InputStreamBase
    {
    public:
        InputStreamBase() {}
        virtual ~InputStreamBase() {}

        // LINE INPUT (console and file)
        virtual void ReadLine(std::string& target) = 0;

        // INPUT$  (console and file)
        virtual std::string Input_N(size_t n) = 0;

        virtual void BeginInput() = 0;
        virtual void InputTo(BAS_BYTE& target) = 0;
        virtual void InputTo(BAS_UBYTE& target) = 0;
        virtual void InputTo(BAS_INT& target) = 0;
        virtual void InputTo(BAS_UINT& target) = 0;
        virtual void InputTo(BAS_LNG& target) = 0;
        virtual void InputTo(BAS_ULONG& target) = 0;
        virtual void InputTo(BAS_OFFS& target) = 0;
        virtual void InputTo(BAS_UOFFS& target) = 0;
        virtual void InputTo(BAS_SNG& target) = 0;
        virtual void InputTo(BAS_DBL& target) = 0;
        virtual void InputTo(BAS_FLT& target) = 0;
        virtual void InputTo(std::string& target) = 0;
        virtual bool EndInputOkp() = 0; // end input, were all fields input?
        /* In console input:
             At call of EndInputOkp, false is returned
             if any of the InputTos caused error or if
             line was not completely emptied by InputTos
           In file input:
             InputTo may span multiple lines, half-read
             line does not matter. EndInputOkp returns false
             only if an InputTo was unsatisfied.
         */

        static inline const char* GetRedoMsg() { return "\n?Redo from start\n"; }

    private:
        InputStreamBase(const InputStreamBase&);
        void operator=(const InputStreamBase&);
    };
