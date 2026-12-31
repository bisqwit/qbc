//$TOKEN        IOCTL
//$STATEMENT    F,S

    void B_StmtIOCTL(int filenumber, const std::string& command)
    {
        // FIXME: IOCTL is unimplemented
        B_ERROR(73);
    }

//$TOKEN        IOCTL$
//$STR_FUNCTION (F)

    std::string B_FuncIOCTL_S(int filenumber)
    {
        // FIXME: IOCTL$ is unimplemented
        B_ERROR(73);
    }
