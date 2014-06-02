#include "tokens.hh"

const std::string GetTokenName(QBtoken tok)
{
    unsigned ch = (unsigned)tok;
    if(ch <= 256)
    {
        if(ch < 32 || ch >= 127)
        {
        literal:
            return "(char)" + std::to_string(ch);
        }
        if(ch == (unsigned)'\'') return "\"'\"";
        return "'" + std::string( std::size_t(1), char(ch) ) + "'";
    }
    switch(tok)
    {
    /* Note: GCC will warn if you fail to define some of the tokens here */
case OPENPARENS:
case CLOSEPARENS:
case ASTERISK:
case PLUS:
case COMMA:
case MINUS:
case PERIOD:
case SLASH:
case SEMICOLON:
case LESSTHAN:
case EQUALS:
case GREATERTHAN:
case BKSLASH:
case CIRCUMFLEX:
case HASHSYM:
    goto literal;

case ABS: return "ABS";
case ACCESS: return "ACCESS";
case ALIAS: return "ALIAS";
case AND: return "AND";
case ANY: return "ANY";
case APPEND: return "APPEND";
case AS: return "AS";
case ASC: return "ASC";
case ATN: return "ATN";
case BASE: return "BASE";
case BEEP: return "BEEP";
case BINARY: return "BINARY";
case BYVAL: return "BYVAL";
case CALL: return "CALL";
case CASE: return "CASE";
case CDBL: return "CDBL";
case CDECL: return "CDECL";
case CHDIR: return "CHDIR";
case CHR_S: return "CHR$";
case CINT: return "CINT";
case CIRCLE: return "CIRCLE";
case CLEAR: return "CLEAR";
case CLNG: return "CLNG";
case CLOSE: return "CLOSE";
case CLS: return "CLS";
case COLONCHAR: return "':'";
case COLOR: return "COLOR";
case COMMAND_S: return "COMMAND$";
case COMMON: return "COMMON";
case CONST: return "CONST";
case COS: return "COS";
case CRLF: return "end of line";
case CSNG: return "CSNG";
case CSRLIN: return "CSRLIN";
case CVD: return "CVD";
case CVI: return "CVI";
case CVL: return "CVL";
case CVS: return "CVS";
case DATA: return "DATA";
case DATE_S: return "DATE$";
case DECLARE: return "DECLARE";
case DEF: return "DEF";
case DEFSEG: return "DEF SEG";
case DIM: return "DIM";
case DO: return "DO";
case DOUBLE: return "DOUBLE";
case DRAW: return "DRAW";
case ELSE: return "ELSE";
case ELSEIF: return "ELSEIF";
case END: return "END";
case ENDDEF: return "END DEF";
case ENDFUNCTION: return "END FUNCTION";
case ENDIF: return "END IF";
case ENDSELECT: return "END SELECT";
case ENDSUB: return "END SUB";
case ENDTYPE: return "END TYPE";
case ENVIRON_S: return "ENVIRON$";
case EQV: return "EQV";
case ERASE: return "ERASE";
case ERL: return "ERL";
case ERR: return "ERR";
case ERROR: return "ERROR";
case EXIT: return "EXIT";
case EXITDEF: return "EXIT DEF";
case EXITDO: return "EXIT DO";
case EXITFOR: return "EXIT FOR";
case EXITFUNCTION: return "EXIT FUNCTION";
case EXITSUB: return "EXIT SUB";
case EXP: return "EXP";
case FIELD: return "FIELD";
case FILEATTR: return "FILEATTR";
case FILES: return "FILES";
case FIX: return "FIX";
case FNIDENTIFIER: return "identifier that begins with FN";
case FOR: return "FOR";
case FRE: return "FRE";
case FREEFILE: return "FREEFILE";
case FUNCTION: return "FUNCTION";
case GET: return "GET";
case GOSUB: return "GOSUB";
case GOTO: return "GOTO";
case GREATEROREQUAL: return ">=";
case HEX_S: return "HEX$";
case IDENTIFIER: return "identifier";
case IF: return "IF";
case IMP: return "IMP";
case INKEY_S: return "INKEY$";
case INP: return "INP";
case INPUT: return "INPUT";
case INPUT_S: return "INPUT$";
case INSTR: return "INSTR";
case INT: return "INT";
case INTEGER: return "INTEGER";
case IS: return "IS";
case KEY: return "KEY";
case KILL: return "KILL";
case LBOUND: return "LBOUND";
case LCASE_S: return "LCASE$";
case LEFT_S: return "LEFT$";
case LEN: return "LEN";
case LESSOREQUAL: return "<=";
case LET: return "LET";
case LINE: return "LINE";
case LINE_INPUT: return "LINE INPUT";
case LIST: return "LIST";
case LOC: return "LOC";
case LOCATE: return "LOCATE";
case LOCK: return "LOCK";
case LOF: return "LOF";
case LOG: return "LOG";
case LONG: return "LONG";
case LOOP: return "LOOP";
case LPOS: return "LPOS";
case LPRINT: return "LPRINT";
case LSET: return "LSET";
case LTRIM_S: return "LTRIM$";
case MID_S: return "MID$";
case MKDIR: return "MKDIR";
case MKD_S: return "MKD$";
case MKI_S: return "MKI$";
case MKL_S: return "MKL$";
case MKS_S: return "MKS$";
case MOD: return "MOD";
case NEXT: return "NEXT";
case NOISE: return "NOISE";
case NOT: return "NOT";
case NOTEQUAL: return "<>";
case NUMBER: return "number";
case OCT_S: return "OCT$";
case OFF: return "OFF";
case ON: return "ON";
case ON_ERROR: return "ON ERROR";
case ON_KEY: return "ON KEY";
case ON_PLAY: return "ON PLAY";
case ON_TIMER: return "ON TIMER";
case OPEN: return "OPEN";
case OPTION: return "OPTION";
case OR: return "OR";
case OUT: return "OUT";
case OUTPUT: return "OUTPUT";
case PAINT: return "PAINT";
case PALETTE: return "PALETTE";
case PALETTE_USING: return "PALETTE USING";
case PEEK: return "PEEK";
case PLAY: return "PLAY";
case PMAP: return "PMAP";
case POINT: return "POINT";
case POKE: return "POKE";
case POS: return "POS";
case PRESET: return "PRESET";
case PRINT: return "PRINT";
case PSET: return "PSET";
case PUT: return "PUT";
case RANDOM: return "RANDOM";
case RANDOMIZE: return "RANDOMIZE";
case READ: return "READ";
case REDIM: return "REDIM";
case REM: return "REM";
case RESTORE: return "RESTORE";
case RESUME: return "RESUME";
case RESUME_NEXT: return "RESUME NEXT";
case RETURN: return "RETURN";
case RIGHT_S: return "RIGHT$";
case RMDIR: return "RMDIR";
case RND: return "RND";
case RSET: return "RSET";
case RTRIM_S: return "RTRIM$";
case SCREEN: return "SCREEN";
case SEEK: return "SEEK";
case SEG: return "SEG";
case SELECT: return "SELECT";
case SGN: return "SGN";
case SHARED: return "SHARED";
case SHELL: return "SHELL";
case SIN: return "SIN";
case SINGLE: return "SINGLE";
case SLEEP: return "SLEEP";
case SOUND: return "SOUND";
case SPACE_S: return "SPACE$";
case SPC: return "SPC";
case SQR: return "SQR";
case STATIC: return "STATIC";
case STEP: return "STEP";
case STOP: return "STOP";
case STRING: return "STRING";
case STRINGCONST: return "string const";
case STRING_S: return "STRING$";
case STR_S: return "STR$";
case SUB: return "SUB";
case SWAP: return "SWAP";
case SYSTEM: return "SYSTEM";
case TAB: return "TAB";
case TAN: return "TAN";
case THEN: return "THEN";
case TIMER: return "TIMER";
case TIME_S: return "TIME$";
case TO: return "TO";
case TYPE: return "TYPE";
case UBOUND: return "UBOUND";
case UCASE_S: return "UCASE$";
case UNTIL: return "UNTIL";
case USING: return "USING";
case VAL: return "VAL";
case VARPTR: return "VARPTR";
case VARPTR_S: return "VARPTR$";
case VARSEG: return "VARSEG";
case VIEW: return "VIEW";
case VIEW_PRINT: return "VIEW PRINT";
case WAIT: return "WAIT";
case WEND: return "WEND";
case WHILE: return "WHILE";
case WIDTH: return "WIDTH";
case WIDTH_F: return "WIDTH_F";
case WIDTH_LPRINT: return "WIDTH LPRINT";
case WINDOW: return "WINDOW";
case WRITE: return "WRITE";
case XOR: return "XOR";
case metaDYNAMIC: return "$DYNAMIC";
case metaSTATIC: return "$STATIC";
case qb64BIT: return "_BIT";
case qbcBIN_S: return "_BIN$";
case qb64BYTE: return "_BYTE";
case qb64OFFSET: return "_OFFSET";
case qb64FLOAT: return "_FLOAT";
case qb64DEFINE: return "_DEFINE";
case qb64DISPLAY: return "_DISPLAY";
case qb64DONTBLEND: return "_DONTBLEND";
case qb64KEYDOWN: return "_KEYDOWN";
case qb64NEWIMAGE: return "_NEWIMAGE";
case qb64UNSIGNED: return "_UNSIGNED";
case qb64UNSIGNEDBIT: return "_UNSIGNED _BIT";
case qb64UNSIGNEDBYTE: return "_UNSIGNED _BYTE";
case qb64UNSIGNEDINTEGER: return "_UNSIGNED INTEGER";
case qb64UNSIGNEDLONG: return "_UNSIGNED LONG";
case qb64UNSIGNEDOFFSET: return "_UNSIGNED _OFFSET";
case qb64SNDBAL: return "_SNDBAL";
case qb64SNDCLOSE: return "_SNDCLOSE";
case qb64SNDCOPY: return "_SNDCOPY";
case qb64SNDOPEN: return "_SNDOPEN";
case qb64SNDPAUSE: return "_SNDPAUSE";
case qb64SNDPAUSED: return "_SNDPAUSED";
case qb64SNDPLAY: return "_SNDPLAY";
case qb64SNDPLAYCOPY: return "_SNDPLAYCOPY";
case qb64SNDPLAYING: return "_SNDPLAYING";
case qb64SNDRATE: return "_SNDRATE";
case qb64SNDRAW: return "_SNDRAW";
case qb64SNDRAWDONE: return "_SNDRAWDONE";
case qb64SNDRAWLEN: return "_SNDRAWLEN";
case qb64SNDRAWOPEN: return "_SNDRAWOPEN";
case qb64SNDSTOP: return "_SNDSTOP";
case qbcSHL: return "_SHL";
case qbcSHR: return "_SHR";
case qbcASIN: return "_ASIN";
case qbcACOS: return "_ACOS";
case qbcSINH: return "_SINH";
case qbcCOSH: return "_COSH";
case qbcTANH: return "_TANH";
case qbcASINH: return "_ASINH";
case qbcACOSH: return "_ACOSH";
case qbcATANH: return "_ATANH";
case qbcATAN2: return "_ATAN2";
    }
    goto literal;
}
