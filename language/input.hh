//$TOKEN        INPUT
//$STATEMENT    ; P ; +"? " << %V
//$NAME         B_StmtINPUT(false, $*)
// Keep cursor on same line; print question mark after prompt
#include "macro/input.hh"

//$TOKEN        INPUT
//$STATEMENT    ; P , %V
//$NAME         B_StmtINPUT(false, $*)
// Keep cursor on same line; do not print question mark after prompt
#include "macro/input.hh"

//$TOKEN        INPUT
//$STATEMENT    P ; +"? " << %V
//$NAME         B_StmtINPUT(true, $*)
// Do not keep cursor on same line; print question mark after prompt
#include "macro/input.hh"

//$TOKEN        INPUT
//$STATEMENT    P , %V
//$NAME         B_StmtINPUT(true, $*)
// Do not keep cursor on same line; do not print question mark after prompt
#include "macro/input.hh"

//$TOKEN        INPUT
//$STATEMENT    ; +"? " << %V
//$NAME         B_StmtINPUT(false, $*)
// Keep cursor on same line; use "?" as prompt
#include "macro/input.hh"

//$TOKEN        INPUT
//$STATEMENT    +"? " << %V
//$NAME         B_StmtINPUT(true, $*)
// Do not keep cursor on same line; use "?" as prompt
#include "macro/input.hh"

//$TOKEN        INPUT
//$STATEMENT    #N , %V
//$NAME         B_StmtINPUT_f($*)
// Input from file

#include "macro/filedescriptor.hh"
#include "macro/stream_input.hh"
#include "macro/input_to.hh"

    template<typename...T>
    void B_StmtINPUT_f(int filenumber, T&&... targets)
    {
        auto& i = GET_STREAM_INPUT(filenumber);
        i.BeginInput();
        B_InputTo(i, std::forward<T>(targets)...);
        if(!i.EndInputOkp()) B_ERROR(62);
    }

//$TOKEN        LINE
//$STATEMENT    <INPUT> ; P ; V
// Keep cursor on same line; read entire line into string var
//$NAME         B_StmtLINEINPUT_keep($*)
#include "macro/stdin.hh"

    template<B_WritableString String>
    void B_StmtLINEINPUT_keep(std::string_view prompt, String& target)
    {
        GET_STDOUT() << prompt;
        B_ReadResponse(target, false);
    }

//$TOKEN        LINE
//$STATEMENT    <INPUT> P ; V
//$NAME         B_StmtLINEINPUT($*)
// Do not keep cursor on same line; read entire line into string var
#include "macro/stdin.hh"

    template<B_WritableString String>
    void B_StmtLINEINPUT(std::string_view prompt, String& target)
    {
        GET_STDOUT() << prompt;
        B_ReadResponse(target, true);
    }

//$TOKEN        LINE
//$STATEMENT    <INPUT> ; V
// Keep cursor on same line; read entire line into string var
//$NAME         B_StmtLINEINPUT_keep($*)
#include "macro/stdin.hh"

    template<B_WritableString String>
    void B_StmtLINEINPUT_keep(String& target)
    {
        B_ReadResponse(target, false);
    }

//$TOKEN        LINE
//$STATEMENT    <INPUT> V
//$NAME         B_StmtLINEINPUT($*)
// Do not keep cursor on same line; read entire line into string var
#include "macro/stdin.hh"

    template<B_WritableString String>
    void B_StmtLINEINPUT(String& target)
    {
        B_ReadResponse(target, true);
    }

//$TOKEN        LINE
//$STATEMENT    <INPUT> #N , V
//$NAME         B_StmtLINEINPUT_f($*)
// Input a line from file into string var

#include "macro/stream_input.hh"

    template<B_WritableString String>
    void B_StmtLINEINPUT_f(int filenumber, String& target)
    {
        GET_STREAM_INPUT(filenumber).ReadLine(target);
    }
