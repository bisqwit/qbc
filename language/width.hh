//$TOKEN        WIDTH
//$STATEMENT    # N,N
//$NAME         B_StmtWIDTH_file($1,$2)

#include "macro/filedescriptor.hh"

    void B_StmtWIDTH_file(int filenumber, int width)
    B_TRACE_BEGIN
    {
        auto i = fdmap.find(filenumber);
        if(i == fdmap.end()) B_ERROR(52); // bad file number
        auto& r = *i->second;
        if(!r.writable) B_ERROR(54);      // bad file mode
        if(width < 1) B_ERROR(5);
        r.fpout.SetXsize(width);
    }
    B_TRACE_END(filenumber,width)

//$TOKEN        WIDTH
//$STATEMENT    <LPRINT> N
//$WARNING      WIDTH LPRINT requires an unavailable printer (runtime error 68)
//$NAME         B_StmtWIDTH_LPRINT($1)

#include "macro/stream_printer.hh"

    void B_StmtWIDTH_LPRINT(int newwidth)
    B_TRACE_BEGIN
    {
        if(newwidth < 1) B_ERROR(5);
        GET_PRINTER().SetXsize(newwidth);
    }
    B_TRACE_END(newwidth)

//$TOKEN        WIDTH
//$STATEMENT    S,N
//$WARNING      WIDTH with a device name is not implemented (runtime error 73)
//$NAME         B_StmtWIDTH_device($1,$2)

    void B_StmtWIDTH_device(const std::string&, int)
    {
        B_ERROR(73);
    }

//$TOKEN        WIDTH
//$STATEMENT    N,N

#include "macro/tty_width.hh"

//$TOKEN        WIDTH
//$STATEMENT    N
//$NAME         B_StmtWIDTH_widthonly($1)

#include "macro/tty_width.hh"

//$TOKEN        WIDTH
//$STATEMENT    ,N
//$NAME         B_StmtWIDTH_heightonly($1)

#include "macro/tty_width.hh"
