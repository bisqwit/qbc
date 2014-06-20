//$TOKEN        END
//$STATEMENT    
    void B_LibDone();

    void B_StmtEND(int code = 0)    __attribute__((noreturn));
    void B_StmtEND(int code)
    {
        B_LibDone();
        std::exit(code);
    }
