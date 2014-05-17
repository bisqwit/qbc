#ifndef bqtStmtHH
#define bqtStmtHH

#include <list>
#include <functional>

#include "autoptr"
#include "tokens.hh"
#include "expr.hh"
#include "lexer.hh"

typedef autoptr<class stmt> stmtp;

class stmt: public ptrable
{
    stmtp prev;
    LexLocation lexloc;
public:
    stmt(const LexLocation& ll);
    virtual ~stmt();

    void set_prev(stmtp p) { prev=p; }

    const stmtp& get_prev() const { return prev; }

    virtual bool MayErr() const { return true; }

    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const { func(prev); }
    virtual void ForEachSubExpr(const expr_visitor& ) const {  }

    const LexLocation& GetLoc() const { return lexloc; }
};

class stmt_if: public stmt
{
public:
    exprp condition;
    stmtp thenp;
    std::list<
        std::pair<exprp, stmtp>
             > elseifp;
    stmtp elsep;
public:
    stmt_if(const LexLocation& ll): stmt(ll) { }

    virtual void Compile() const;
    virtual bool MayErr() const
    {
        /* FIXME: Error may happen in elseifs too */
        if(condition->MayErr()) return true;
        for(const auto& e: elseifp)
        {
            if(e.first->MayErr()) return true;
        }
        return false;
    }

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};
class stmt_select: public stmt
{
public:
    exprp ref;
    std::list<
        std::pair<exprp, stmtp>
             > cases;
public:
    stmt_select(const LexLocation& ll): stmt(ll) { }

    virtual void Compile() const;
    virtual bool MayErr() const { return ref->MayErr(); }

    bool IsEntirelyIntegerCase() const;
    bool IsEntirelyGotoCase() const;
    bool IsEntirelyGosubCase() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};
class stmt_doloop: public stmt
{
public:
    exprp precondition;
    exprp postcondition;
    stmtp bodyp;
public:
    stmt_doloop(const LexLocation& ll): stmt(ll) { }

    virtual void Compile() const;
    virtual bool MayErr() const { return (precondition&&precondition->MayErr())
                                     || (postcondition&&postcondition->MayErr()); }

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};
class stmt_for: public stmt
{
public:
    exprp var;
    exprp begin, end, step;
    stmtp bodyp;
public:
    stmt_for(const LexLocation& ll): stmt(ll) { }

    virtual void Compile() const;
    virtual bool MayErr() const { return var->MayErr()
                                     || (begin&&begin->MayErr())
                                     || (end&&end->MayErr())
                                     || (step&&step->MayErr()); }

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};
class stmt_labelref: public stmt
{
public:
    QBtoken token;
    // GOTO, GOSUB or ON_ERROR, or RESTORE
    // Tokens:
    //  GOTO, GOSUB, ON_ERROR, RESTORE
    //  RETURN
    //  EXITDEF, EXITDO, EXITSUB, EXITFUNCTION, EXITFOR
    //  RESUME, RESUMENEXT
    //  STOP, END
    exprp label; // May only be expr_label
    // label only used by GOTO, GOSUB, ON_ERROR, RESTORE,
    //                    ON_TIMER, ON_KEY, ON_PLAY
    //                    RESUME and RETURN
    exprp param;

    stmt_labelref(const LexLocation& ll, QBtoken tok, exprp l=0) :
        stmt(ll), token(tok), label(l), param(0) { }

    void set_label(exprp l) { label=l; }

    virtual bool MayErr() const
    {
        return token == STOP
            || token == END
            || token == RESUME
            || token == RETURN
            || (param && param->MayErr());
    }

    void set_params(const std::vector<exprp>& p)
    {
        if(p.size() >= 1)
        label = p.size() >= 1 ? p[p.size()-1] : (exprp)0; // last param
        param = p.size() >= 2 ? p[0]          : (exprp)0;
    }

    void set_lvalue_map(const std::vector<bool>& ) {}
    void set_pattern(const std::string&) { }

public:
    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};
class stmt_read: public stmt
{
    exprp target;
public:
    stmt_read(const LexLocation& ll, exprp t) : stmt(ll), target(t) { }
public:
    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};
class stmt_let: public stmt
{
    exprp target;
    exprp value;
public:
    stmt_let(const LexLocation& ll, exprp t, exprp v): stmt(ll), target(t), value(v) { }
public:
    virtual void Compile() const;
    virtual bool MayErr() const { return target->MayErr() || value->MayErr(); }

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};

class stmt_print: public stmt // PRINT, LPRINT, PRINT #, WRITE #, PRINT USING.
{
public:
    exprp target;
    bool is_lprint; // Printer?
    exprp using_string;

    std::list<std::pair<QBtoken, exprp> > params;

    // Note: When parsing the USING format, SPC/TAB/CRLF do not consume a pattern.
public:
    stmt_print(const LexLocation& ll) : stmt(ll), is_lprint(false) { }

    void SetFile(exprp p)       { target = p; }
    void SetLPRINT()            { is_lprint = true; }
    void SetFormat(exprp p)     { using_string = p; }
    void AppendExpr(exprp p)    { params.push_back(std::make_pair((QBtoken)0, p)); OptimizeTail(); }

    // Cursor position control:
    void AppendSPCfunc(exprp p) { params.push_back(std::make_pair(SPC, p)); }
    void AppendTABfunc(exprp p) { params.push_back(std::make_pair(TAB, p)); }
    void AppendTab()     { params.push_back(std::make_pair(TAB,  nullptr)); } // The ',' operator
    void AppendNewline() { params.push_back(std::make_pair(CRLF, nullptr)); }
    // For number printing:
    void AppendSpace()   { AppendExpr(new expr_string(" ")); }
    // For WRITE:
    void AppendQuoteCh() { AppendExpr(new expr_string("\"")); }
    void AppendCommaCh() { AppendExpr(new expr_string(",")); }
private:
    void OptimizeTail();
public:
    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};

class stmt_input: public stmt // INPUT, INPUT #, LINE INPUT, LINE INPUT #
{
public:
    exprp source;
    bool is_linput; // Line input? Line input has no prompt.
    exprp prompt;   // Default prompt is "?". Not used for LINEINPUT.
    bool keep_cursor;
    std::list<exprp> params;
public:
    stmt_input(const LexLocation& ll) : stmt(ll), is_linput(false), keep_cursor(false) { }

    void SetFile(exprp p)   { source = p; }
    void SetLINEINPUT()     { is_linput = true; }
    void SetPrompt(exprp p) { prompt = p; }
    void SetKeepCursor()    { keep_cursor=true; }
    void AppendTarget(exprp p) { params.push_back(p); }
public:
    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};

class stmt_fileopen: public stmt
{
    exprp filename;
    exprp filenumber;
    QBtoken mode;   // RANDOM(access=1-3),OUTPUT(access=2),INPUT(access=1),APPEND(access=2),BINARY(access=1-3)
    exprp mode_str; // Evaluated at runtime, used in GW-BASIC syntax
    int access;     // 0=mode_str is used,    1=read, 2=write, 3=read+write
    int locking;    // 0=undefined or shared, 1=read, 2=write, 3=read+write
    exprp reclen;   // LEN=expression
public:
    stmt_fileopen(const LexLocation& ll, exprp fn,exprp num, exprp mstr, int ac, int lk, exprp rl)
        : stmt(ll), filename(fn),filenumber(num), mode_str(mstr), access(ac), locking(lk), reclen(rl)
    {
    }
    stmt_fileopen(const LexLocation& ll, exprp fn,exprp num, QBtoken md, int ac, int lk, exprp rl)
        : stmt(ll), filename(fn),filenumber(num), mode(md), access(ac), locking(lk), reclen(rl)
    {
    }
public:
    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};

class stmt_redim: public stmt
{
    exprp target;
    std::vector<std::pair<exprp, exprp> > dimensions;
public:
    stmt_redim(const LexLocation& ll, exprp t, const std::vector<std::pair<exprp, exprp> >& d)
        : stmt(ll), target(t), dimensions(d)
    {
    }
public:
    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};

class stmt_erase: public stmt
{
    exprp target;
public:
    stmt_erase(const LexLocation& ll, exprp t) : stmt(ll), target(t)
    {
    }
public:
    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};

class stmt_subcall: public stmt
{
    std::string name;
    std::vector<exprp> params;
public:
    stmt_subcall(const LexLocation& ll, const std::string& n) : stmt(ll), name(n) { }
    stmt_subcall(const LexLocation& ll, const std::string& n,
                 const std::vector<exprp>& p) : stmt(ll), name(n), params(p) { }
public:
    const std::string& getname() const { return name; }

    virtual bool MayErr() const
    {
        for(size_t a=0, b=params.size(); a<b; ++a)
            if(params[a]->MayErr()) return true;
        return false;
    }

    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};

class stmt_label: public stmt
{
    std::string label;
public:
    stmt_label(const LexLocation& ll) : stmt(ll), label(0) { }
    stmt_label(const LexLocation& ll, const std::string& l) : stmt(ll), label(l) { }

public:
    virtual void Compile() const;
    virtual bool MayErr() const { return false; }

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};

class stmt_lib_stmt: public stmt
{
    QBtoken token;
    std::vector<exprp> params;
    std::vector<bool> lvaluemap;
    std::string pattern;
public:
    /* Note: Params must not be written into */

    stmt_lib_stmt(const LexLocation& ll, QBtoken t, const std::string& pat = {})
        : stmt(ll), token(t), pattern(pat) {}
    stmt_lib_stmt(const LexLocation& ll, QBtoken t,exprp p, const std::string& pat = {})
        : stmt(ll), token(t), params{p}, pattern(pat) {}
    stmt_lib_stmt(const LexLocation& ll, QBtoken t,exprp p1,exprp p2, const std::string& pat = {})
        : stmt(ll), token(t), params{p1,p2}, pattern(pat) {}
    stmt_lib_stmt(const LexLocation& ll, QBtoken t,exprp p1,exprp p2,exprp p3, const std::string& pat = {})
        : stmt(ll), token(t), params{p1,p2,p3}, pattern(pat) {}
    stmt_lib_stmt(const LexLocation& ll, QBtoken t,exprp p1,exprp p2,exprp p3,exprp p4, const std::string& pat = {})
        : stmt(ll), token(t), params{p1,p2,p3,p4}, pattern(pat) {}

    void set_params(const std::vector<exprp>& p) { params=p; }
    void set_lvalue_map(const std::vector<bool>& l) { lvaluemap=l; }
    void set_pattern(const std::string& p) { pattern=p; }

public:
    virtual void Compile() const;

    virtual void ForEachSubStmt(const std::function<void(const stmt*)>& func) const;
    virtual void ForEachSubExpr(const expr_visitor& func) const;
};



#endif
