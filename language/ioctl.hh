//$TOKEN        IOCTL
//$STATEMENT    F,S
//$WARNING      IOCTL is not implemented (runtime error 73)

    void B_StmtIOCTL(int filenumber, const std::string& command)
    {
        // FIXME: IOCTL is unimplemented
        B_ERROR_ARGS(73,filenumber,command);
    }

//$TOKEN        IOCTL$
//$STR_FUNCTION (F)
//$WARNING      IOCTL$ is not implemented (runtime error 73)

    std::string B_FuncIOCTL_S(int filenumber)
    {
        // FIXME: IOCTL$ is unimplemented
        B_ERROR_ARGS(73,filenumber);
    }
