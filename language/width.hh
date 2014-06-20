//$TOKEN        WIDTH
//$STATEMENT    # N,N
//$NAME         B_StmtWIDTH_file($1,$2);

    void B_StmtWIDTH_file(int filenumber, int width)
    {
        #warning "FIXME: WIDTH_file is unimplemented"
    }

//$TOKEN        WIDTH
//$STATEMENT    <LPRINT> N
//$NAME         B_StmtWIDTH_LPRINT($1);

    #warning "FIXME: WIDTH LPRINT is unimplemented"


//$TOKEN        WIDTH
//$STATEMENT    n?,n

#include "macro/screen_base.hh"

    void B_StmtWIDTH(int w,int h)
    {
        CurScreen->SetWinSize(std::pair<int,int>(w,h), false);
    }

//$TOKEN        WIDTH
//$STATEMENT    S,N
//$NAME         B_StmtWIDTH_device($1,$2);

    void B_StmtWIDTH_device(const std::string& devname, int width)
    {
        #warning "FIXME: WIDTH_device is unimplemented"
    }
