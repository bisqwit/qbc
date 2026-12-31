//$TOKEN	RUN
//$STATEMENT	L
//$NAME		B_StmtRUN
#include "macro/run.hh"

//$TOKEN	RUN
//$STATEMENT	S
//$WARNING      RUN with a filename is not implemented (runtime error 73)
//$NAME		B_RunFile($1)

    void B_RunFile(const std::string&)
    {
        // Loading another BASIC program is not implemented.
        B_ERROR(73); // Advanced feature unavailable
    }

//$TOKEN	RUN
//$STATEMENT
//$NAME		B_StmtRUN
#include "macro/run.hh"
