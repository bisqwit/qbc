#ifndef bqtExprHH
#define bqtExprHH

//#define BINDING_DEBUG

#include <string>
#include <vector>
#include <functional>

#include <memory>

typedef std::unique_ptr<class expr> exprp;

#include "tristate"
#include "tokens.hh"
#include "symtables.hh"
#include "lexer.hh"
#include "types.hh"

enum ExprCompileDefs
{
    exprdef_nothingparticular,
    exprdef_may_produce_char_from_string,
    exprdef_cast_to_int,
    exprdef_membername,
    exprdef_pure_condition
};


/* std::function cannot include default parameters */
class expr_visitor: public std::function<void(
                        const expr*, tristate write_target/* = false*/,
                        const std::string& name/*=""*/, unsigned param_index/*=0*/)>
{
    typedef std::function<void(const expr*,tristate,const std::string&,unsigned)> parent;
public:
    template<typename T>
    expr_visitor(const T& b) : parent(b) { }

    inline void operator() (const expr* e,tristate w=false,const std::string& n="",unsigned p=0) const
        { parent::operator() (e, w, n,p); }
};


class expr
{
public:
    expr();
    virtual ~expr();

    tristate is_num() const;
    tristate is_string() const;
    virtual TypeP GetType() const = 0;
    virtual bool is_const() const { return false; }

    virtual bool MayErr() const { return true; }
    virtual bool IsComparison() const { return false; }

    virtual expr* optimized() &&
    {
        // FIXME: uh
        return this;
    }

    virtual std::string Compile(ExprCompileDefs defs=exprdef_nothingparticular) const;

    virtual void ForEachSubExpr(const expr_visitor& ) const {  }

    virtual bool IsSameAs(const expr& ) const { return false; }
};

class expr_string: public expr
{
    std::string value;
public:
    expr_string(): value() { }
    expr_string(const char* v) : value(v) { }
    expr_string(const std::string& v) : value(v) { }

    virtual TypeP GetType() const { return TypeStr; }
    virtual bool is_const() const  { return true; }

    const std::string& get() const { return value; }

    virtual std::string Compile(ExprCompileDefs defs) const;
    virtual bool MayErr() const { return false; }

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    virtual bool IsSameAs(const expr& ) const;
};

class expr_number: public expr
{
    typedef long long int itype;
    typedef long double ftype;
    TypeP type;
    itype int_val;
    ftype float_val;
public:
    expr_number() : type(TypeInt), int_val(0), float_val(0) { }
    expr_number(long long int i) : type(), int_val(), float_val() { InitIntImpl(i); }
    expr_number(long int i)      : type(), int_val(), float_val() { InitIntImpl(i); }
    expr_number(unsigned long i) : type(), int_val(), float_val() { InitIntImpl(i); }
    expr_number(int i)           : type(), int_val(), float_val() { InitIntImpl(i); }
    expr_number(long long int i, TypeP t) : type(t),int_val(i),float_val(i) {}
    expr_number(long int i, TypeP t)      : type(t),int_val(i),float_val(i) {}
    expr_number(int i, TypeP t)           : type(t),int_val(i),float_val(i) {}
    expr_number(long double f, TypeP t=TypeDbl)   : type(t),int_val((itype)f),float_val(f) {}
    expr_number(double f, TypeP t=TypeDbl)        : type(t),int_val((itype)f),float_val(f) {}

    virtual TypeP GetType() const { return type; }
    virtual bool is_const() const  { return true; }

    bool is_int() const;
    long double   get_f() const;
    long long int get_i() const;

private:
    void InitIntImpl(long long int i)
    {
        int_val = i;
        if(i >= 0x80000000u)   type = TypeUlong;
        else if(i >= 0x10000u) type = TypeLng;
        else if(i >= 0x8000u)  type = TypeUint;
        else if(i >= 0x100u)   type = TypeInt;
        else if(i >= 0x80u)    type = TypeUbyte;
        else if(i >= -0x80)    type = TypeByte;
        else if(i >= -0x8000)  type = TypeInt;
        else type = TypeLng;
    }

public:
    virtual std::string Compile(ExprCompileDefs defs) const;
    virtual bool MayErr() const { return false; }

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    virtual bool IsSameAs(const expr& ) const;
};


class expr_unary: public expr
{
public:
    QBtoken token;
    exprp p;
public:
    expr_unary(QBtoken tok, exprp&& a) : token(tok), p(std::move(a)) { }

    virtual TypeP GetType() const;

    virtual expr* optimized() &&;

    virtual std::string Compile(ExprCompileDefs defs) const;
    virtual bool MayErr() const { return false; }

    virtual bool IsComparison() const { return token==NOT && p->IsComparison(); }

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    virtual bool IsSameAs(const expr& ) const;
};

class expr_binary: public expr
{
public:
    QBtoken token;
    exprp p0, p1;
public:
    expr_binary(QBtoken tok, exprp&& a, exprp&& b) : token(tok), p0(std::move(a)), p1(std::move(b)) { }

    virtual TypeP GetType() const;
    /* Note: IMP and EQV have been eliminated in the parse phase. */

    virtual expr* optimized() &&;

    virtual std::string Compile(ExprCompileDefs defs) const;

    virtual bool IsComparison() const;

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    exprp& get_p0() { return p0; }
    exprp& get_p1() { return p1; }

    virtual bool IsSameAs(const expr& ) const;
};

class expr_label: public expr
{
    std::string label;
public:
    expr_label() : label(0) { }
    expr_label(const std::string& l) : label(l) { }
    expr_label(long long int i) : label( std::to_string(i) ) { }

    virtual TypeP GetType() const { return 0; }

    const std::string& get_label() const { return label; }

    virtual std::string Compile(ExprCompileDefs defs) const;
    virtual bool MayErr() const { return false; }

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    virtual bool IsSameAs(const expr& ) const;
};

class expr_userfun: public expr
{
    std::string name;
    TypeP type;
    std::vector<exprp> params;
public:
    expr_userfun(const std::string& n) : name(n), type(), params() { }
    expr_userfun(const std::string& n,
                 TypeP t,
                 std::vector<exprp>&& p) : name(n), type(t), params(std::move(p)) { }

    const std::string& getname() const { return name; }

    virtual TypeP GetType() const { return type; }

    friend class expr_var;

    virtual std::string Compile(ExprCompileDefs defs) const;

    std::string Compile(ExprCompileDefs defs, bool is_statement) const;

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    exprp& get_param(std::size_t a) { return params[a]; }

    virtual bool IsSameAs(const expr& ) const;
};

class expr_builtin_numeric: public expr
{
    LexLocation lexloc;
    QBtoken token;
    std::vector<exprp> params;
    std::vector<bool> lvaluemap;
    std::string pattern;
public:
    expr_builtin_numeric(const LexLocation& l, QBtoken tok, const std::string& p="")
        : lexloc(l), token(tok), params(), lvaluemap(), pattern(p) { }
    expr_builtin_numeric(const LexLocation& l, QBtoken tok, exprp&& a)
        : lexloc(l), token(tok), params(), lvaluemap(), pattern()
        { params.emplace_back(std::move(a)); }

    expr_builtin_numeric(QBtoken tok, const std::string& p="")
        : token(tok), params(), lvaluemap(), pattern(p) { }
    expr_builtin_numeric(QBtoken tok, exprp&& a)
        : token(tok), params(), lvaluemap(), pattern()
        { params.emplace_back(std::move(a)); }

    void set_params(std::vector<exprp>&& p) { params=std::move(p); }
    void set_lvalue_map(const std::vector<bool>& l) { lvaluemap=l; }
    void set_pattern(const std::string& p) { pattern=p; }

    QBtoken GetToken() const { return token; }

    virtual TypeP GetType() const;

    virtual expr* optimized() &&;

    virtual std::string Compile(ExprCompileDefs defs) const;

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    virtual bool IsSameAs(const expr& ) const;
};

class expr_builtin_string: public expr
{
    LexLocation lexloc;
    QBtoken token;
    std::vector<exprp> params;
    std::vector<bool> lvaluemap;
    std::string pattern;
public:
    expr_builtin_string(const LexLocation& l, QBtoken tok, const std::string& p="")
        : lexloc(l), token(tok), params(), lvaluemap(), pattern(p) { }
    expr_builtin_string(const LexLocation& l, QBtoken tok, exprp&& a)
        : lexloc(l), token(tok), params(), lvaluemap(), pattern()
      { params.emplace_back(std::move(a)); }

    expr_builtin_string(QBtoken tok, const std::string& p="")
        : token(tok), params(), lvaluemap(), pattern(p) { }
    expr_builtin_string(QBtoken tok, exprp&& a)
        : token(tok), params(), lvaluemap(), pattern()
      { params.emplace_back(std::move(a)); }

    void set_params(std::vector<exprp>&& p) { params=std::move(p); }
    void set_lvalue_map(const std::vector<bool>& l) { lvaluemap=l; }
    void set_pattern(const std::string& p) { pattern=p; }

    QBtoken GetToken() const { return token; }
    exprp&  GetParam(std::size_t n)            { return params[n]; }
    const exprp& GetParam(std::size_t n) const { return params[n]; }
    std::size_t GetNumParams() const { return params.size(); }

    virtual TypeP GetType() const { return TypeStr; }

    virtual expr* optimized() &&;

    virtual std::string Compile(ExprCompileDefs defs) const;

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    virtual bool IsSameAs(const expr& ) const;
};

/* These can only occur in select-case */
class expr_caseelse: public expr
{
public:
    expr_caseelse() { }

    virtual TypeP GetType() const { return 0; }

    virtual bool is_const() const { return true; }

    virtual std::string Compile(ExprCompileDefs defs) const;

    virtual void ForEachSubExpr(const expr_visitor& func) const;
};
class expr_caseis: public expr
{
public:
    QBtoken token; // relational comparison operator
    exprp ref;
public:
    expr_caseis(QBtoken t, exprp&& r) : token(t), ref(std::move(r)){ }

    virtual TypeP GetType() const { return 0; }

    virtual bool is_const() const { return ref->is_const(); }

    virtual std::string Compile(ExprCompileDefs defs) const;

    virtual void ForEachSubExpr(const expr_visitor& func) const;
};
class expr_caserange: public expr
{
public:
    exprp min, max;
public:
    expr_caserange(exprp&& mi, exprp&& ma) : min(std::move(mi)), max(std::move(ma)) { }

    virtual TypeP GetType() const { return 0; }

    virtual bool is_const() const { return min->is_const() && max->is_const(); }

    virtual std::string Compile(ExprCompileDefs defs) const;

    virtual void ForEachSubExpr(const expr_visitor& func) const;
};
class expr_caseor: public expr
{
public:
    exprp a,b;
public:
    expr_caseor(exprp&& aa, exprp&& bb) : a(std::move(aa)), b(std::move(bb)) { }

    virtual TypeP GetType() const { return 0; }

    virtual bool is_const() const { return a->is_const() && b->is_const(); }

    virtual std::string Compile(ExprCompileDefs defs) const;

    virtual void ForEachSubExpr(const expr_visitor& func) const;
};


class expr_var: public expr
{
    std::string name;
    std::vector<exprp> indexes;
    bool array_as_whole = false;
    std::unique_ptr<expr_var> member;            // NULL if none
    TypeP type;
public:
    expr_var(const std::string& n) : name(n) {}

    virtual TypeP GetType() const { return type; }
    virtual bool is_const() const { return false; }

    void addindex(exprp&& p)    { indexes.emplace_back( std::move(p) ); }
    void addmember(expr_var* m) { member.reset(m); }

    bool hasmember() const { return member.get(); }
    bool hasindexes() const { return !indexes.empty(); }
    std::size_t numindexes() const { return indexes.size(); }
    bool iswholearray() const { return array_as_whole; }
    void setwholearray(bool b=true) { array_as_whole = b; }

    bool isarray() const { return iswholearray() || hasindexes(); }

    const std::string& getname() const { return name; }
    expr_var& getmember() const { return *member.get(); }
    const exprp& getindex(unsigned n) const { return indexes[n]; }

    void set_type(TypeP t) { type=t; }

    expr_userfun* convert_to_functioncall(TypeP type) &&;

    virtual std::string Compile(ExprCompileDefs defs) const;
    virtual bool MayErr() const
    {
        if(type && (
          type->arraytype == TypeInfo::DynamicArray
       || type->arraytype == TypeInfo::ParamArray
         )) return true;

        for(unsigned a=0; a<indexes.size(); ++a)
            if(indexes[a]->MayErr()) return true;
        return false;
    }

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    virtual bool IsSameAs(const expr& ) const;
};

class expr_returnvalueholder: public expr_var
{
public :
    explicit expr_returnvalueholder(const std::string& n)
        : expr_var(n) { }

    virtual std::string Compile(ExprCompileDefs defs) const;
    virtual bool MayErr() const { return false; }

    virtual void ForEachSubExpr(const expr_visitor& func) const;
};

class expr_lubound: public expr
{
    QBtoken token;
    exprp var;
    exprp num_index;
public:
    expr_lubound(QBtoken t, exprp&& a, exprp&& b = std::unique_ptr<expr>(new expr_number(1)))
        : token(t), var(std::move(a)), num_index(std::move(b)) { }

    virtual TypeP GetType() const { return TypeLng; }
    virtual bool is_const() const
    {
        if(!num_index->is_const()) return false;
        // Return true if "name" is a $STATIC array, false otherwise.
        return false;
    }

    virtual std::string Compile(ExprCompileDefs defs) const;

    virtual void ForEachSubExpr(const expr_visitor& func) const;

    virtual bool IsSameAs(const expr& ) const;
};


static inline void OptimizeExprp(exprp& ptr)
{
    if(!ptr.get()) return;
    expr* e = std::move(*(expr*)ptr.get()).optimized();
    if(e == ptr.get()) return;
    ptr.reset(e);
}

#endif
