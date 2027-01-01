//$TOKEN        EOF
//$NUM_FUNCTION (F)
//$NAME         B_FuncEOF($*)

#include "macro/filedescriptor.hh"

    int B_FuncEOF(BAS_INT filenumber)
    B_TRACE_BEGIN
    {
        auto fp = B_File(filenumber).Prepare(false);
        int c = std::fgetc(fp);
        if(c == EOF)
        {
            if(std::ferror(fp)) B_ERROR_Errno();
            return -1;
        }
        if(std::ungetc(c, fp) == EOF) B_ERROR(57);
        return 0;
    }
    B_TRACE_END(filenumber)
