#include <vector>
#include <cstdio>
#include <list>
#include <algorithm>

#include "lexer.hh"
#include "dprintf.hh"
#include "binding.hh"
#include "stringfun.hh" // For Trim()

struct saved_yy_context
{
    LexLocation loc;
    LexLocation loc_at_begin_of_token;
    std::FILE *fp;

    std::vector<char>::iterator buffer_limit;
    std::vector<char>::iterator buffer_cursor;
    std::vector<char>::iterator buffer_marker;
    std::vector<char>::iterator buffer_begin;
    std::vector<char> buffer;
    int condition;

    void InitBuffer()
    {
        buffer.clear();
        buffer_limit  = buffer.begin();
        buffer_cursor = buffer.begin();
        buffer_marker = buffer.begin();
        buffer_begin  = buffer.begin();
    }
    void Catchup()
    {
        buffer.erase(buffer.begin(), buffer_cursor);
        buffer_cursor = buffer.begin();
        buffer_marker = buffer.begin();
        buffer_begin  = buffer.begin();
        buffer_limit  = buffer.end();
        loc_at_begin_of_token = loc;
        FillBuffer(1);
    }
    void FillBuffer(unsigned n)
    {
        if( (buffer_limit-buffer_cursor) <= n)
            n -= (buffer_limit - buffer_cursor);
        if(!fp || !n) return;

        std::size_t cursor = buffer_cursor - buffer.begin();
        std::size_t marker = buffer_marker - buffer.begin();
        std::size_t begin  = buffer_begin  - buffer.begin();

        for(; n > 0; --n)
        {
            int c;
            do c = std::fgetc(fp); while(c == '\r' || c == '\32');
            if(c == '_')
            {
                do { c = std::fgetc(fp); } while(c == '\r' || c == '\32');
                if(c == '\n') c = std::fgetc(fp);
                else { ungetc(c, fp); c = '_'; }
            }
            if(c == EOF) { std::fclose(fp); fp = nullptr; break; }
            switch(c)
            {
                case '\n': ++loc.line; loc.col=1; break;
                case '\t': loc.col = 1 + ((loc.col+7)&~7); break;
                default: ++loc.col;
            }

            buffer.push_back( char(c) );
        }
        if(!fp)
        {
            buffer.push_back('\32');
        }
        buffer_cursor = buffer.begin() + cursor;
        buffer_marker = buffer.begin() + marker;
        buffer_begin  = buffer.begin() + begin;
        buffer_limit = buffer.end();
    }

    void Debug(int state, char ch)
    {
#ifdef LEXER_DEBUG
        dprintf(dp_lexer, "Lexer state%6d with '%c'; Row %d,column %d - Buffer(%4u/%2u): %s\n",
                state,ch, loc_at_begin_of_token.line,loc_at_begin_of_token.col,
                (unsigned)buffer.size(), (unsigned) Get().size(), Get().c_str());
#else
        state=state; ch=ch;
#endif
    }

    std::string Get(std::size_t skip_begin=0, std::size_t skip_end=0) const
    {
        return std::string( buffer_begin+skip_begin, buffer_cursor-skip_end );
    }
};

static saved_yy_context ctx;
static std::list<saved_yy_context> contexts;
static QBtoken prev_return = CRLF;
#define Return return prev_return=(QBtoken)

LexerResult yylval;

void yyStartFile(std::FILE *fp, const char *name)
{
    ctx.loc.line     = 1;
    ctx.loc.col      = 1;
    ctx.loc.filename = name;
    /* .fp and .state are filled at $INCLUDE. */
    ctx.fp           = fp;
    ctx.condition    = -1;
    ctx.InitBuffer();
}
bool yyEndFile(void)
{
    if(ctx.fp) std::fclose(ctx.fp);
    if(contexts.empty()) return false;

    ctx = std::move( contexts.back() );
    contexts.pop_back();
    return true;
}
const LexLocation& yyGetLocation()
{
     return ctx.loc_at_begin_of_token;
}

const std::string LexLocation::stringify() const
{
    return filename + ":" + std::to_string(line) + ":" + std::to_string(col);
}

void yyerror(const std::string& msg)
{
    yyerror(msg, ctx.loc);
}
void yyerror(const std::string& msg, const LexLocation& loc)
{
    dprintf(dp_errors, "\n%s: Error: %s\n", loc.stringify().c_str(), msg.c_str());
}

static char cur_deftype = '!';
static void DefVarType(int begin, int end)
{
    begin = toupper(begin);
    end   = toupper(end);
    if(begin > end) { int c=begin;begin=end;end=c; } /* ensure correct order */
    SetDefVarType( (char)begin, (char)end, cur_deftype);
}

QBtoken LexerGetToken()
{
/*!re2c

digit = [0-9];
blank = [ \t];


re2c:define:YYCTYPE = "unsigned char";
re2c:yych:conversion = 1;
re2c:indent:string = "    ";
re2c:define:YYLIMIT  = "ctx.buffer_limit";
re2c:define:YYCURSOR = "ctx.buffer_cursor";
re2c:define:YYMARKER = "ctx.buffer_marker";
re2c:define:YYFILL   = "ctx.FillBuffer";
re2c:define:YYDEBUG  = "ctx.Debug";
*/
    enum YYCONDTYPE { yycINITIAL, yycDEFCMD, yycDATA, yycCOMMENT, yycCOMMENT_NOTMETA, yycINCLUDE };

    #define YYGETCONDITION()   ctx.condition
    #define YYSETCONDITION(n)  ctx.condition=(n)

//RESCAN:
    ctx.Catchup();
/*!re2c

    /* Grammar begins: */

    /* Exception: DEFTYPE commands */
<INITIAL>'DEFINT'  => DEFCMD   { cur_deftype = '%'; ctx.Catchup(); goto yyc_DEFCMD; }
<INITIAL>'DEFSNG'  => DEFCMD   { cur_deftype = '!'; ctx.Catchup(); goto yyc_DEFCMD; }
<INITIAL>'DEFDBL'  => DEFCMD   { cur_deftype = '#'; ctx.Catchup(); goto yyc_DEFCMD; }
<INITIAL>'DEFSTR'  => DEFCMD   { cur_deftype = '$'; ctx.Catchup(); goto yyc_DEFCMD; }
<INITIAL>'DEFLNG'  => DEFCMD   { cur_deftype = '&'; ctx.Catchup(); goto yyc_DEFCMD; }

    /* Exception: DATA */
<INITIAL>'DATA'    => DATA     { Return DATA; }

    /* Exception: Comments */
<INITIAL>'REM'        { if(prev_return != COLONCHAR && prev_return != CRLF && prev_return != NUMBER) Return REM;
             /* REM starts a comment only when at statement boundary */
                        YYSETCONDITION(yycCOMMENT); ctx.Catchup(); goto yyc_COMMENT; }
<INITIAL>"'"       => COMMENT { ctx.Catchup(); goto yyc_COMMENT; }

    /* Logical operators */
<INITIAL>'IMP'        { Return IMP; }
<INITIAL>'EQV'        { Return EQV; }
<INITIAL>'XOR'        { Return XOR; }
<INITIAL>'OR'         { Return  OR; }
<INITIAL>'AND'        { Return AND; }
<INITIAL>'NOT'        { Return NOT; }

<INITIAL>'MOD'        { Return MOD; }
<INITIAL>'_SHL'       { Return qbcSHL; }
<INITIAL>'_SHR'       { Return qbcSHR; }

    /* If stuff */
<INITIAL>'IF'         { Return IF; }
<INITIAL>'THEN'       { Return THEN; }
<INITIAL>'ELSE'       { Return ELSE; }
<INITIAL>'ELSEIF'     { Return ELSEIF; }
<INITIAL>'END' blank+ 'IF'   { Return ENDIF; }

    /* Switch stuff */
<INITIAL>'SELECT'     { Return SELECT; }
<INITIAL>'CASE'       { Return CASE; }
<INITIAL>'END' blank+ 'SELECT'  { Return ENDSELECT; }
<INITIAL>'IS'         { Return IS; }

    /* Loop stuff */
<INITIAL>'DO' blank+ 'WHILE' { Return DOWHILE; }
<INITIAL>'DO' blank+ 'UNTIL' { Return DOUNTIL; }
<INITIAL>'LOOP' blank+ 'WHILE' { Return LOOPWHILE; }
<INITIAL>'LOOP' blank+ 'UNTIL' { Return LOOPUNTIL; }
<INITIAL>'DO'         { Return DO; }
<INITIAL>'LOOP'       { Return LOOP; }
<INITIAL>'WHILE'      { Return DOWHILE; }
<INITIAL>'WEND'       { Return LOOP; }
<INITIAL>'EXIT' blank+ 'DO'  { Return EXITDO; }

    /* Sub stuff */
<INITIAL>'SUB'           { Return SUB; }
<INITIAL>'END' blank+ 'SUB'     { Return ENDSUB; }
<INITIAL>'EXIT' blank+ 'SUB'    { Return EXITSUB; }
<INITIAL>'DECLARE' blank+ 'SUB' { Return DECLARESUB; }
<INITIAL>'FUNCTION'           { Return FUNCTION; }
<INITIAL>'END' blank+ 'FUNCTION'     { Return ENDFUNCTION; }
<INITIAL>'EXIT' blank+ 'FUNCTION'    { Return EXITFUNCTION; }
<INITIAL>'DECLARE' blank+ 'FUNCTION' { Return DECLAREFUNCTION; }

    /* For stuff */
<INITIAL>'FOR'        { Return FOR; }
<INITIAL>'TO'         { Return TO; }
<INITIAL>'STEP'       { Return STEP; }
<INITIAL>'NEXT'       { Return NEXT; }
<INITIAL>'EXIT' blank+ 'FOR' { Return EXITFOR; }

    /* Typedef stuff */
<INITIAL>'ANY'        { Return ANY; }
<INITIAL>'_BYTE'      { Return qb64BYTE; }
<INITIAL>'_BIT'       { Return qb64BIT; }
<INITIAL>'_UNSIGNED' blank+ '_BYTE'   { Return qb64UNSIGNEDBYTE; }
<INITIAL>'_UNSIGNED' blank+ '_BIT'    { Return qb64UNSIGNEDBIT; }
<INITIAL>'_UNSIGNED' blank+ 'INTEGER' { Return qb64UNSIGNEDINTEGER; }
<INITIAL>'_UNSIGNED' blank+ 'LONG'    { Return qb64UNSIGNEDLONG; }
<INITIAL>'INTEGER'    { Return INTEGER; }
<INITIAL>'SINGLE'     { Return SINGLE; }
<INITIAL>'DOUBLE'     { Return DOUBLE; }
<INITIAL>'STRING'     { Return STRING; }
<INITIAL>'LONG'       { Return LONG; }
<INITIAL>'AS'         { Return AS; }
<INITIAL>'TYPE'       { Return TYPE; }
<INITIAL>'END' blank+ 'TYPE' { Return ENDTYPE; }
<INITIAL>'SHARED'     { Return SHARED; }
<INITIAL>'DIM'        { Return DIM; }
<INITIAL>'REDIM'      { Return REDIM; }
<INITIAL>'ERASE'      { Return ERASE; }
<INITIAL>'CONST'      { Return CONST; }
<INITIAL>'OPTION' blank+ 'BASE' { Return OPTION_BASE; }
<INITIAL>'STATIC'     { Return STATIC; }

    /* Control stuff */
<INITIAL>'ERROR'      { Return ERROR; }
<INITIAL>'RESUME'     { Return RESUME; }
<INITIAL>'RESUME' blank+ 'NEXT' { Return RESUMENEXT; }
<INITIAL>'GOTO'       |
         'GO' blank+ 'TO'    { Return GOTO; }
<INITIAL>'GOSUB'      { Return GOSUB; }
<INITIAL>'RETURN'     { Return RETURN; }
<INITIAL>'RESTORE'    { Return RESTORE; }
<INITIAL>'READ'       { Return READ; }
<INITIAL>'CALL'       { Return CALL; }
<INITIAL>'END'        { Return END; }
<INITIAL>'CLEAR'      { Return CLEAR; }

    /* Something */
<INITIAL>'DEF' blank+ 'SEG'  { Return DEFSEG; }
<INITIAL>'BYVAL'      { Return BYVAL; }
<INITIAL>'CDECL'      { Return CDECL; }
<INITIAL>'ALIAS'      { Return ALIAS; }
<INITIAL>'SEG'        { Return SEG; }
<INITIAL>'COMMON'     { Return COMMON; }

    /* File stuff */
<INITIAL>'OPEN'       { Return OPEN; }
<INITIAL>'OUTPUT'     { Return OUTPUT; }
<INITIAL>'INPUT'      { Return INPUT; }
<INITIAL>'APPEND'     { Return APPEND; }
<INITIAL>'RANDOM'     { Return RANDOM; }
<INITIAL>'BINARY'     { Return BINARY; }
<INITIAL>'WRITE'      { Return WRITE; }
<INITIAL>'ACCESS'     { Return ACCESS; }
<INITIAL>'LOCK'       { Return LOCK; }
<INITIAL>'CLOSE'      { Return CLOSE; }
<INITIAL>'SEEK'       { Return SEEK; }
<INITIAL>'KILL'       { Return KILL; }
<INITIAL>'FILES'      { Return FILES; }
<INITIAL>'CHDIR'      { Return CHDIR; }
<INITIAL>'MKDIR'      { Return MKDIR; }
<INITIAL>'RMDIR'      { Return RMDIR; }
<INITIAL>'FIELD'      { Return FIELD; }

    /* Other I/O stuff */
<INITIAL>'LINE' blank+ 'INPUT'  { Return LINEINPUT; }
<INITIAL>"?" blank+ "#"         { Return PRINT_F; }
<INITIAL>'PRINT' blank+ "#"     { Return PRINT_F; }
<INITIAL>'LINE' blank+ 'INPUT' blank+ "#" { Return LINEINPUT_F; }
<INITIAL>'INPUT' blank+ "#"     { Return INPUT_F; }
<INITIAL>"?"          { Return PRINT; }
<INITIAL>'PRINT'      { Return PRINT; }
<INITIAL>'USING'      { Return USING; }
<INITIAL>'LPRINT'     { Return LPRINT; }
<INITIAL>'LSET'       { Return LSET; }
<INITIAL>'RSET'       { Return RSET; }

    /* Graphics */
<INITIAL>'LOCATE'     { Return LOCATE; }
<INITIAL>'GET'        { Return GET; }
<INITIAL>'PUT'        { Return PUT; }
<INITIAL>'SCREEN'     { Return SCREEN; }
<INITIAL>'PALETTE'    { Return PALETTE; }
<INITIAL>'PALETTE' blank+ 'USING'  { Return PALETTE_USING; }
<INITIAL>'VIEW' blank+ 'PRINT'  { Return VIEWPRINT; }
<INITIAL>'VIEW'       { Return VIEW; }
<INITIAL>'PSET'       { Return PSET; }
<INITIAL>'PRESET'     { Return PRESET; }
<INITIAL>'LINE'       { Return LINE; }
<INITIAL>'CIRCLE'     { Return CIRCLE; }
<INITIAL>'PAINT'      { Return PAINT; }
<INITIAL>'DRAW'       { Return DRAW; }
<INITIAL>'COLOR'      { Return COLOR; }
<INITIAL>'CLS'        { Return CLS; }
<INITIAL>'WIDTH'      { Return WIDTH; }
<INITIAL>'WIDTH' blank+ 'LPRINT' { Return WIDTH_LPRINT; }
<INITIAL>'WIDTH' blank+ "#" { Return WIDTH_F; }
<INITIAL>'WINDOW'     { Return WINDOW; }
<INITIAL>'PMAP'       { Return PMAP; }
<INITIAL>'_NEWIMAGE'  { Return qb64NEWIMAGE; }
<INITIAL>'_DONTBLEND' { Return qb64DONTBLEND; }
<INITIAL>'_KEYDOWN'   { Return qb64KEYDOWN; }

    /* Other */
<INITIAL>'BEEP'       { Return BEEP; }
<INITIAL>'SLEEP'      { Return SLEEP; }
<INITIAL>'LET'        { Return LET; }
<INITIAL>'ON'         { Return ON; }
<INITIAL>'OFF'        { Return OFF; }
<INITIAL>'LIST'       { Return LIST; }
<INITIAL>'PLAY'       { Return PLAY; }
<INITIAL>'STOP'       { Return STOP; }
<INITIAL>'POKE'       { Return POKE; }
<INITIAL>'SYSTEM'     { Return SYSTEM; }
<INITIAL>'SHELL'      { Return SHELL; }
<INITIAL>'OUT'        { Return OUT; }
<INITIAL>'WAIT'       { Return WAIT; }
<INITIAL>'ON' blank+ 'KEY'    { Return ON_KEY; }
<INITIAL>'ON' blank+ 'PLAY'   { Return ON_PLAY; }
<INITIAL>'ON' blank+ 'ERROR'  { Return ON_ERROR; }
<INITIAL>'ON' blank+ 'TIMER'  { Return ON_TIMER; }
<INITIAL>'KEY'        { Return KEY; }
<INITIAL>'RANDOMIZE'  { Return RANDOMIZE; }

    /* Functions without parameters*/
<INITIAL>'INKEY$'     { Return INKEY_S; }
<INITIAL>'CSRLIN'     { Return CSRLIN; }
<INITIAL>'FREEFILE'   { Return FREEFILE; }
<INITIAL>'COMMAND$'   { Return COMMAND_S; }
<INITIAL>'DATE$'      { Return DATE_S; }
<INITIAL>'TIME$'      { Return TIME_S; }
<INITIAL>'TIMER'      { Return TIMER; }
<INITIAL>'ERL'        { Return ERL; }
<INITIAL>'ERR'        { Return ERR; }
<INITIAL>'RND'        { Return RND; }
        /* Functions taking strings */
<INITIAL>'ASC'        { Return ASC; }
<INITIAL>'LEN'        { Return LEN; }
<INITIAL>'CVD'        { Return CVD; }
<INITIAL>'CVI'        { Return CVI; }
<INITIAL>'CVL'        { Return CVL; }
<INITIAL>'CVS'        { Return CVS; }
<INITIAL>'LTRIM$'     { Return LTRIM_S; }
<INITIAL>'RTRIM$'     { Return RTRIM_S; }
<INITIAL>'LCASE$'     { Return LCASE_S; }
<INITIAL>'UCASE$'     { Return UCASE_S; }
<INITIAL>'VAL'        { Return VAL; }
        /* Functions with mixed parameters */
<INITIAL>'ENVIRON$'   { Return ENVIRON_S; /* also takes strings */ }
<INITIAL>'FILEATTR'   { Return FILEATTR; /* two args */ }
<INITIAL>'FRE'        { Return FRE;       /* also takes strings */ }
<INITIAL>'INSTR'      { Return INSTR; }
<INITIAL>'MID$'       { Return MID_S; }
<INITIAL>'LEFT$'      { Return LEFT_S; }
<INITIAL>'RIGHT$'     { Return RIGHT_S; }
        /* Functions taking numbers */
<INITIAL>'ABS'        { Return ABS; }
<INITIAL>'ATN'        { Return ATN; }
<INITIAL>'CDBL'       { Return CDBL; }
<INITIAL>'CINT'       { Return CINT; }
<INITIAL>'CHR$'       { Return CHR_S; }
<INITIAL>'CLNG'       { Return CLNG; }
<INITIAL>'COS'        { Return COS; }
<INITIAL>'SIN'        { Return SIN; }
<INITIAL>'CSNG'       { Return CSNG; }
<INITIAL>'EXP'        { Return EXP; }
<INITIAL>'FIX'        { Return FIX; }
<INITIAL>'HEX$'       { Return HEX_S; }
<INITIAL>'INP'        { Return INP; }
<INITIAL>'INPUT$'     { Return INPUT_S; }
<INITIAL>'INT'        { Return INT; }
<INITIAL>'LOC'        { Return LOC; }
<INITIAL>'LOF'        { Return LOF; }
<INITIAL>'LOG'        { Return LOG; }
<INITIAL>'LPOS'       { Return LPOS; }
<INITIAL>'MKD$'       { Return MKD_S; }
<INITIAL>'MKI$'       { Return MKI_S; }
<INITIAL>'MKL$'       { Return MKL_S; }
<INITIAL>'MKS$'       { Return MKS_S; }
<INITIAL>'OCT$'       { Return OCT_S; }
<INITIAL>'POINT'      { Return POINT; /* gfx */ }
<INITIAL>'PEEK'       { Return PEEK; }
<INITIAL>'POS'        { Return POS; }
<INITIAL>'SPC'        { Return SPC; }
<INITIAL>'SQR'        { Return SQR; }
<INITIAL>'STR$'       { Return STR_S; }
<INITIAL>'STRING$'    { Return STRING_S; }
<INITIAL>'TAB'        { Return TAB; }
<INITIAL>'TAN'        { Return TAN; }
<INITIAL>'SPACE$'     { Return SPACE_S; }
        /* Meta-functions */
<INITIAL>'LBOUND'     { Return LBOUND; /* array */ }
<INITIAL>'UBOUND'     { Return UBOUND; /* array */ }
<INITIAL>'VARPTR'     { Return VARPTR;   /* any */ }
<INITIAL>'VARPTR$'    { Return VARPTR_S; /* any */ }
<INITIAL>'VARSEG'     { Return VARSEG;   /* any */ }

<INITIAL>'DEF'        { Return DEF; }
<INITIAL>'END' blank+ 'DEF'    { Return ENDDEF; }
<INITIAL>'EXIT' blank+ 'DEF'   { Return EXITDEF; }

<INITIAL>'FN' [a-zA-Z] [a-zA-Z0-9]* ("~"? "%%" | "~" [%&] | [!#$%&]?)

    { yylval.str = std::move(ctx.Get()); Return FNIDENTIFIER; }

<INITIAL>     [a-zA-Z] [a-zA-Z0-9]* ("~"? "%%" | "~" [%&] | [!#$%&]?)

    { yylval.str = std::move(ctx.Get()); Return IDENTIFIER; }

<INITIAL> [-+]?  digit+ [%&] {
    //fprintf(stderr, "Integer: '%s'\n", yytext);
    auto s = ctx.Get(); const char* yytext = s.c_str();
    char *endp;
    yylval.had_sign = *yytext=='-' || *yytext=='+';
    if(*yytext=='+') ++yytext;

    yylval.number  = (strtoll(yytext,&endp,10));
    yylval.numtype = *endp;
    Return NUMBER;
  }

<INITIAL>'&H' [0-9a-fA-F]+ [%&]? {
    //fprintf(stderr, "Hex integer: '%s'\n", yytext);
    auto s = ctx.Get(); const char* yytext = s.c_str();
    char*endp;
    yylval.number  = (strtoll(yytext+2,&endp,16));
    yylval.numtype = *endp ? *endp : '%';
    //fprintf(stderr, "-> %Lg\n", yylval.number);
    Return NUMBER;
  }

<INITIAL>'&O' [0-7]+ [%&]? {
    //fprintf(stderr, "Octal integer: '%s'\n", yytext);
    auto s = ctx.Get(); const char* yytext = s.c_str();
    char*endp;
    yylval.number  = (strtoll(yytext+2,&endp,8));
    yylval.numtype = *endp ? *endp : '%';
    //fprintf(stderr, "-> %Lg\n", yylval.number);
    Return NUMBER;
  }

<INITIAL>'&B' [0-1]+ [%&]? {
    //fprintf(stderr, "Binary integer: '%s'\n", yytext);
    auto s = ctx.Get(); const char* yytext = s.c_str();
    char*endp;
    yylval.number  = (strtoll(yytext+2,&endp,2));
    yylval.numtype = *endp ? *endp : '%';
    //fprintf(stderr, "-> %Lg\n", yylval.number);
    Return NUMBER;
  }

<INITIAL> [-+]? digit+ ("." digit*)? ('e' [+-]? digit+)? [!#]?   |
          [-+]?         "." digit+   ('e' [+-]? digit+)? [!#]? {
    auto s = ctx.Get(); const char* yytext = s.c_str();
    char*endp;
    yylval.had_sign = *yytext=='-' || *yytext=='+';
    if(*yytext=='+') ++yytext;
    yylval.number   = (strtold(yytext,&endp));
    yylval.numtype  = *endp;
    if(!*endp)
    {
        yylval.numtype = '#';
        if(yylval.number == (float)yylval.number) yylval.numtype = '!';
        if(yylval.number == (long)yylval.number) yylval.numtype = '&';
        if(yylval.number == (short)yylval.number) yylval.numtype = '%';
    }
    Return NUMBER;
  }

<INITIAL> "#" digit* {
    auto s = ctx.Get(1,0); // Skip '#'
    const char* yytext = s.c_str();
    yylval.number  = (strtoll(yytext,0,10));
    yylval.numtype = '%';
    Return FILENUM;
  }

<INITIAL> ":" [ \t:]* { Return COLONCHAR; }
<INITIAL> "\n"+       { Return CRLF; }

<INITIAL> "<="    { Return LESSOREQUAL; }
<INITIAL> ">="    { Return GREATEROREQUAL; }
<INITIAL> "<>"    |
          "><"    |
          "!="    { Return NOTEQUAL; }

<INITIAL>'"' [^"\n]* ["\n]  {
    yylval.str = ctx.Get(1,1); // Skip '#' and remove '"'
    //fprintf(stderr, "String: '%s'\n", yylval.str.c_str());
    if(ctx.buffer_cursor[-1] == '\n') --ctx.buffer_cursor; // unput linefeed
    Return STRINGCONST;
  }

<INITIAL>"-"     { Return MINUS; }
<INITIAL>"<"     { Return LESSTHAN; }
<INITIAL>">"     { Return GREATERTHAN; }
<INITIAL>"="     { Return EQUALS; }
<INITIAL>"+"     { Return PLUS; }
<INITIAL>"*"     { Return ASTERISK; }
<INITIAL>"/"     { Return SLASH; }
<INITIAL>"\\"    { Return BKSLASH; }
<INITIAL>","     { Return COMMA; }
<INITIAL>";"     { Return SEMICOLON; }
<INITIAL>"("     { Return OPENPARENS; }
<INITIAL>")"     { Return CLOSEPARENS; }
<INITIAL>"."     { Return PERIOD; }
<INITIAL>"^"     { Return CIRCUMFLEX; }

<INITIAL>blank+  { /* blank   */ ctx.Catchup(); goto yyc_INITIAL; }

<DEFCMD>  [A-Z] "-" [A-Z] { DefVarType(ctx.buffer_begin[0], ctx.buffer_begin[2]); ctx.Catchup(); goto yyc_DEFCMD; }
<DEFCMD>  [A-Z]           { DefVarType(ctx.buffer_begin[0], ctx.buffer_begin[0]); ctx.Catchup(); goto yyc_DEFCMD; }
<DEFCMD>  [, \t]+         { /* Ignore comma and space */ ctx.Catchup();; goto yyc_DEFCMD; }
<DEFCMD>  ":" [ \t:]    => INITIAL  { Return COLONCHAR; /* end of def */ }
<DEFCMD>  "\n"+         => INITIAL  { Return CRLF;      /* end of def */ }
<DEFCMD>  "'"           => COMMENT  { ctx.Catchup(); goto yyc_COMMENT; }

<DATA>  '"' [^"\n]* ["\n]  {
    yylval.str = ctx.Get(1,1); // Skip '#' and remove '"'
    //fprintf(stderr, "Data string (quoted): '%s'\n", yylval.str.c_str());
    if(ctx.buffer_cursor[-1] == '\n') --ctx.buffer_cursor; // unput linefeed
    Return STRINGCONST;
  }

<DATA>  [ \t]+      { /* Ignore space in DATA */ ctx.Catchup(); goto yyc_DATA; }
<DATA>  [^":,\n \t][^:,\n]*  {
    yylval.str = Trim(ctx.Get(0,0));
    //fprintf(stderr, "Data string (unquoted): '%s'\n", yylval.str.c_str());
    /* ltrim and rtrim the string - qb does that too. */
    Return STRINGCONST;
  }
<DATA>  ","        { Return COMMA; }
<DATA>  ":" [ \t:]*  => INITIAL { Return COLONCHAR; /* end of data */ }
<DATA>  "\n"+        => INITIAL { Return CRLF;      /* end of data */ }

<COMMENT>  '$DYNAMIC'       { Return metaDYNAMIC; }
<COMMENT>  '$STATIC'        { Return metaSTATIC;  }
<COMMENT>  '$INCLUDE:' blank+ "'" => INCLUDE { ctx.Catchup(); goto yyc_INCLUDE; }
<COMMENT>  "\n"+    => INITIAL { Return CRLF; }
<COMMENT>  [ \t]+           { /* ignore spaces */ goto yyc_COMMENT; }
                   /* anything else: meta-statements no longer recognized */
<COMMENT>  .        :=> COMMENT_NOTMETA

<COMMENT_NOTMETA>  "\n"+  => INITIAL  { Return CRLF; }
<COMMENT_NOTMETA>  [^\n]+    { /* Ignore longest possible blobs until newline */ goto yyc_COMMENT_NOTMETA; }

<INCLUDE>  [^'\n]* => INITIAL {
    auto s = ctx.Get(); const char* yytext = s.c_str();
    dprintf(dp_lexer, "Meta $INCLUDE: '%s'\n", yytext);

    contexts.emplace_back( std::move(ctx) );

    FILE* fp = std::fopen(yytext, "rt");
    if(!fp)
    {
        dprintf(dp_errors, "Error: unable to open include file %s", yytext);
        ctx.fp = nullptr;
        return static_cast<QBtoken>(0);
    }

    yyStartFile(fp, yytext);
  }
<INCLUDE>  "'"  :=> COMMENT_NOTMETA

<*>      "\032" => INITIAL { // ^Z
    bool e = yyEndFile();
    if(!e) { Return static_cast<QBtoken>(0); }
    ctx.Catchup(); goto yyc_INITIAL;
}
<*> .      => INITIAL { dprintf(dp_errors, "Unknown character: '%c'\n", ctx.buffer_cursor[-1]); goto yyc_INITIAL; }
*/


}
