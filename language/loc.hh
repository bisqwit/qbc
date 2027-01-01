//$TOKEN        LOC
//$NUM_FUNCTION (F)

#include "macro/filedescriptor.hh"

    BAS_LNG B_FuncLOC(BAS_INT number)
    B_TRACE_BEGIN
    {
        auto& file = B_File(number);
        auto position = ftello(file.stream.get());
        if(position<0) B_ERROR_Errno();
        if(file.Mode()==5) return position;
        if(file.Mode()==2)
        {
            if(!file.record_width) B_ERROR(5);
            return position/file.record_width;
        }
        return position/128;
    }
    B_TRACE_END(number)
