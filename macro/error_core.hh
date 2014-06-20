#include <cstdio>
#include <execinfo.h> /* GNU libc backtrace support */

    /* This table of error messages comes almost directly
     * from QuickBASIC. Most of the messages are obsolete,
     * but they're maintained for compatibility with older
     * BASIC versions such as GW-BASIC.
     * (!) indicates that the message does not exist in QB.
     */
    static const char* const ErrorMessages[] =
    {
        "NEXT without FOR", //1,
        "Syntax error", //2,
        "RETURN without GOSUB", //3,
        "Out of DATA", //4,
        "Illegal function call", //5,
        "Overflow", //6,
        "Out of memory", //7,
        "Label not defined", //8,
        "Subscript out of range", //9,
        "Duplicate definition", //10,
        "Division by zero", //11,
        "Illegal in direct mode", //12,
        "Type mismatch", //13,
        "Out of string space", //14,
        "String too long", // 15 (!)
        "String formula too complex", //16,
        "Cannot continue", //17,
        "Function not defined", //18,
        "No RESUME", //19,
        "RESUME without error", //20,
        "Unprintable error", // 21
        "Missing operand", // 22 (!)
        "Line buffer overflow", // 23 (!)
        "Device timeout", //24,
        "Device fault", //25,
        "FOR without NEXT", //26,
        "Out of paper", //27,
        nullptr,
        "WHILE without WEND", //29,
        "WEND without WHILE", //30,
        nullptr,
        nullptr,
        "Duplicate label", //33,
        nullptr,
        "Subprogram not defined", //35,
        "Subprogram already in use", //36 (!),
        "Argument-count mismatch", //37,
        "Array not defined", //38,
        "CASE ELSE expected", //39,
        "Variable required", //40,
        nullptr,nullptr,nullptr,nullptr,
        nullptr,nullptr,nullptr,nullptr,
        nullptr,
        "FIELD overflow", //50,
        "Internal error", //51,
        "Bad file name or number", //52,
        "File not found", //53,
        "Bad file mode", //54,
        "File already open", //55,
        "FIELD statement active", //56,
        "Device I/O error", //57,
        "File already exists", //58,
        "Bad record length", //59,
        nullptr,
        "Disk full", //61,
        "Input past end of file", //62,
        "Bad record number", //63,
        "Bad file name", //64,
        nullptr,
        "Direct statement in file", //66,
        "Too many files", //67,
        "Device unavailable", //68,
        "Communication-buffer overflow", //69,
        "Permission denied", //70,
        "Disk not ready", //71,
        "Disk-media error", //72,
        "Advanced feature unavailable", //73,
        "Rename across disks", //74,
        "Path/File access error", //75,
        "Path not found", //76,
        "Deadlock", //77,

        "Too many open files", // 78 (QBC)
        "Stack overflow", // 79 (QBC)
        "STOP" // 80 (QBC)
    };

    void B_Error_Terminate() __attribute__((noreturn));
    void B_Error_Terminate()
    {
        const unsigned max_trace = 64;
        void* backtraces[max_trace];
        int n_trace    = backtrace(backtraces, max_trace);
        char** symbols = backtrace_symbols(backtraces, n_trace);

        if(n_trace > 0)
        {
            std::fprintf(stderr, "Backtrace:\n");
            for(int n=0; n<n_trace; ++n)
                std::fprintf(stderr, "%4d -- %p (%s)\n", n, backtraces[n], symbols[n]);
        }
        std::abort();
    }
