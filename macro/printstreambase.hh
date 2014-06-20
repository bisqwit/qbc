    struct PrintCRLFtag { };
    struct PrintSPCtag  { int count; };
    struct PrintTABtag  { int count; };
    struct PrintNextTABtag { };

    class PrintStreamBase
    {
    public:
        PrintStreamBase() {}
        virtual ~PrintStreamBase() {}

        template<typename T, typename std::enable_if<B_IsFloatType<T>::value,void*>::type = nullptr>
        PrintStreamBase& operator<< (const T& v)
        {
            std::ostringstream s; s << v; WriteWithFitCheck( s.str() ); return *this;
        }
        template<typename T, typename std::enable_if<std::is_integral<T>::value,void*>::type = nullptr>
        PrintStreamBase& operator<< (T v)
        {
            WriteWithFitCheck( std::to_string(v) ); return *this;
        }
        PrintStreamBase& operator<< (const std::string& v)
        {
            WriteWithFitCheck(v); return *this;
        }
        PrintStreamBase& operator<< (const char* v)
        {
            WriteWithFitCheck(v); return *this;
        }
        PrintStreamBase& operator<< (char v)
        {
            WriteWithFitCheck(&v, 1); return *this;
        }

        inline PrintStreamBase& operator<< (PrintCRLFtag)    { DoCRLF();       return *this; }
        inline PrintStreamBase& operator<< (PrintNextTABtag) { DoNextTAB();    return *this; }
        inline PrintStreamBase& operator<< (PrintSPCtag t)   { DoSPC(t.count); return *this; }
        inline PrintStreamBase& operator<< (PrintTABtag t)   { DoTAB(t.count); return *this; }

        virtual void Write(const void* buf, size_t n) = 0;

        // DoCRLF is not the same as either '\r' nor '\n'.
        // Only on terminal, '\r' and '\n' both produce the same as DoCRLF().
        // In files, DoCRLF() produces '\r\n' whereas CHR$ produces individual bytes.
        virtual void DoCRLF() = 0;

        virtual unsigned GetXpos() const = 0;  // 0..n-1
        virtual unsigned GetXsize() const = 0; // n. 0 = infinite (files)

        // SPC() actually produces space characters. It does not only move the cursor.
        void DoSPC(int count)
        {
            if(count < 0) count = 0;

            unsigned xsize = GetXsize();
            if(xsize) count %= xsize;

            std::string spaces(count, ' ');
            Write(&spaces[0], spaces.size());
        }
        void DoTAB(int newpos)
        {
            --newpos;
            if(newpos < 0) newpos = 0;
            int xpos = GetXpos();
            unsigned xsize = GetXsize();
            if(xsize) newpos %= xsize;

            if(newpos < xpos) { xpos=newpos=0; DoCRLF(); }
            if(newpos > xpos) Write(std::string(newpos-xpos, ' '));
        }
        void DoNextTAB()
        {
            const unsigned ColumnWidth = 14;
            static const char SpaceBuf[ColumnWidth+1] = "              "; // 14 spaces
            int xpos = GetXpos();
            int columnpos   = xpos % ColumnWidth;
            int need_spaces = ColumnWidth - columnpos;
            if(CheckFit(need_spaces))
                Write(SpaceBuf, need_spaces);
        }
    private:
        bool CheckFit(int n_columns) // no const, it may print CRLF
        {
            int xsize = GetXsize(); if(!xsize) return true;
            int xpos = GetXpos();
            if(xpos+n_columns < xsize) return true;
            if(xpos > 0) DoCRLF();
            return false;
        }
        void WriteWithFitCheck(const void* buf, std::size_t n)
        {
            CheckFit(n);
            Write(buf, n);
        }
        void WriteWithFitCheck(const std::string& s)
        {
            WriteWithFitCheck(s.data(), s.size());
        }
        void Write(const std::string& s)
        {
            Write(s.data(), s.size());
        }

    private:
        PrintStreamBase(const PrintStreamBase&);
        void operator=(const PrintStreamBase&);
    };
