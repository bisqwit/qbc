#include <iostream>
#include <cmath>

using namespace std;

#include "expr.hh"
#include "basfun.hh"
#include "stmt.hh"
#include "typenameof.hh"

expr::expr()
{
}
expr::~expr()
{
}

//static const std::string TypeToString(TypeP p)
//{
//    return p->Dump();
//}

tristate expr::is_num() const
{
    TypeP t = GetType();
#ifdef BINDING_DEBUG
    //dprintf(dp_declare, "is_num? %s\n", t?TypeToString(t).c_str():"NULL");
#endif
    if(!t) return maybe; // unknown
    return !t->is_array() && t->is_num();
}

tristate expr::is_string() const
{
    TypeP t = GetType();
#ifdef BINDING_DEBUG
    //dprintf(dp_declare, "is_string? %s\n", t?TypeToString(t).c_str():"NULL");
#endif
    if(!t) return maybe; // unknown
    return !t->is_array() && t->is_string();
}

bool expr_number::is_int() const
{
    if(!type) return false;
    if(type->is_array()) return false;
    return type->Type == TypeType::Integer
        || type->Type == TypeType::Long
        || type->Type == TypeType::Byte
        || type->Type == TypeType::UnsignedInteger
        || type->Type == TypeType::UnsignedLong
        || type->Type == TypeType::UnsignedByte
        || float_val == int_val;
}
long double   expr_number::get_f() const { return is_int() ? int_val : float_val; }
long long int expr_number::get_i() const { return is_int() ? int_val : BasCINT(float_val); }

TypeP expr_unary::GetType() const
{
    TypeP t = p->GetType();
    if(t && token == NOT)
        switch(t->Type)
        {
            case TypeType::Byte:
            case TypeType::UnsignedByte:
            case TypeType::UnsignedInteger:
            case TypeType::UnsignedLong:
            case TypeType::Long:         return t;
            default: return TypeInt;
        }
    return t;
}

expr* expr_unary::optimized() &&
{
    expr_number* n = dynamic_cast<expr_number*> (&*p);
    switch(token)
    {
        case MINUS: if(n) return (new expr_number(- n->get_i())); break;
        case NOT:   if(n) return (new expr_number(~ n->get_i())); break;
        default: break;
    }
    return std::move(*this).expr::optimized();
}

static int IntegerLevel(TypeType type)
{
    // Unsigned types are EVEN
    switch(type)
    {
        case TypeType::UnsignedLong:    return 6;
        case TypeType::Long:            return 5;
        case TypeType::UnsignedInteger: return 4;
        case TypeType::Integer:         return 3;
        case TypeType::UnsignedByte:    return 2;
        case TypeType::Byte:            return 1;

        case TypeType::UnsignedBit:
        case TypeType::Bit:
            // TODO
            break;

        case TypeType::UserType:
        case TypeType::Single:
        case TypeType::Double:
        case TypeType::String:
            break;
    }
    return -1;
}
static TypeP TypeForLevel(int level)
{
    switch(level)
    {
        case 6: return TypeUlong;
        case 5: return TypeLng;
        case 4: return TypeUint;
        case 3: return TypeInt;
        case 2: return TypeUint;
        case 1: return TypeByte;
    }
    return nullptr;
}

TypeP expr_binary::GetType() const
{
    // choices:
    //   OR, XOR, AND, comparisons, plus, minus, MOD, '\\', mul, div, '^'

    // Is the output an integer?
    bool always_signed_result   = false;
    bool never_promote          = false;
    bool always_unsigned_result = false;
    bool always_integer         = false;
    bool maybe_integer          = false;

    switch(token)
    {
        case OR: case XOR: case AND:
        case qbcSHR:
            never_promote  = true;
            always_integer = true;
            break;

        case GREATERTHAN: case LESSTHAN: case EQUALS:
        case NOTEQUAL: case LESSOREQUAL: case GREATEROREQUAL:
            always_signed_result = true;
            always_integer       = true;
            break;

        case MOD:
            always_unsigned_result = true;
            always_integer         = true;
            break;

        case BKSLASH:
        case qbcSHL:
            always_integer = true;
            break;

        case PLUS: case MINUS: case ASTERISK:
            maybe_integer  = true;
            break;

        default: break;
    }
    TypeP a = p0->GetType(); if(!a) return a;
    TypeP b = p1->GetType(); if(!b) return b;

    int intlevel_a = IntegerLevel(a->Type);
    int intlevel_b = IntegerLevel(b->Type);
    int intlevel_min = std::min(intlevel_a, intlevel_b);
    int intlevel_max = std::max(intlevel_a, intlevel_b);
    //std::cout << "/* atype=" << a->Dump() << ", btype=" << b->Dump() << " */";

    if(always_integer
    || (maybe_integer && intlevel_min >= 1))
    {
        int return_type = intlevel_max;
        if(!never_promote && return_type < 3) return_type = 3;
        if(return_type < 1) return_type = 1;
        return TypeForLevel(return_type);
    }

    if(a->Type == TypeType::String || b->Type == TypeType::String) return TypeStr;
    if(a->Type == TypeType::Single && b->Type == TypeType::Single) return TypeSng;
    if(a->Type == TypeType::UserType || b->Type == TypeType::UserType) return 0;
    return TypeDbl;
}

bool expr_binary::IsComparison() const
{
    switch(token)
    {
        case LESSTHAN:
        case GREATERTHAN:
        case EQUALS:
        case LESSOREQUAL:
        case GREATEROREQUAL:
        case NOTEQUAL:
            return true;
        case AND:
        case OR:
            return p0->IsComparison() || p1->IsComparison();
        default: break;
    }
    return false;
}

expr* expr_binary::optimized() &&
{
    expr_string* s0 = dynamic_cast<expr_string*> (&*p0);
    expr_string* s1 = dynamic_cast<expr_string*> (&*p1);
    switch(token)
    {
        #define stringop(t,op,p) if(s0&&s1) return (new t((s0->get() op s1->get()) p)); break
        case PLUS:           stringop(expr_string,+,);
        case LESSTHAN:       stringop(expr_number,<,?-1:0);
        case GREATERTHAN:    stringop(expr_number,>,?-1:0);
        case EQUALS:         stringop(expr_number,==,?-1:0);
        case LESSOREQUAL:    stringop(expr_number,<=,?-1:0);
        case GREATEROREQUAL: stringop(expr_number,>=,?-1:0);
        case NOTEQUAL:       stringop(expr_number,!=,?-1:0);
        #undef stringop
        default: break;
    }

    expr_number* n0 = dynamic_cast<expr_number*> (&*p0);
    expr_number* n1 = dynamic_cast<expr_number*> (&*p1);
    switch(token)
    {
        #define numberop(t,op,p) if(n0&&n1) return (new t((n0->get_f() op n1->get_f()) p)); break
        case PLUS: numberop(expr_number,+,);
        case MINUS: numberop(expr_number,-,);
        case SLASH:
        {
            // FIXME: Avoid division by zero

            numberop(expr_number,/,);
        }

        case ASTERISK:
        {
            // Change a * (1 SHL b)  into a SHL b

            expr_binary* b1 = dynamic_cast<expr_binary*> (&*p1);
            if(b1 && b1->token == qbcSHL)
            {
                expr_number *bn0 = dynamic_cast<expr_number*> (&*b1->p0);
                if(bn0 && bn0->is_int() && bn0->get_i() == 1)
                {
                    // Move their p1 here
                    exprp tmp = std::move(b1->p1); p1 = std::move(tmp);
                    token = qbcSHL;
                    // reoptimize
                    return std::move(*this).optimized();
                }
            }

            numberop(expr_number,*,);
        }

        case BKSLASH:
        {
            // Change  a / (1 SHL b)  into a SHR b

            expr_binary* b1 = dynamic_cast<expr_binary*> (&*p1);
            if(b1 && b1->token == qbcSHL)
            {
                expr_number *bn0 = dynamic_cast<expr_number*> (&*b1->p0);
                if(bn0 && bn0->is_int() && bn0->get_i() == 1)
                {
                    // Move their p1 here
                    exprp tmp = std::move(b1->p1); p1 = std::move(tmp);
                    token = qbcSHR;
                    // reoptimize
                    return std::move(*this).optimized();
                }
            }

            if(n0&&n1) return (new expr_number(BasINT(n0->get_i() / n1->get_i()))); // FIXME: How about longs?
        }

        case CIRCUMFLEX:
        {
            if(n0 && n0->is_int() && n0->get_i() == 2 && p1->GetType()->is_integer())
            {
                // Change 2^x into 1 << x
                p0.reset(new expr_number(1));
                token = qbcSHL;
                return std::move(*this).expr::optimized();
            }
            if(n0&&n1) return (new expr_number(std::pow(n0->get_f(), n1->get_f()))); break;
        }

        case LESSTHAN:       numberop(expr_number,<,?-1:0);
        case GREATERTHAN:    numberop(expr_number,>,?-1:0);
        case EQUALS:         numberop(expr_number,==,?-1:0);
        case LESSOREQUAL:    numberop(expr_number,<=,?-1:0);
        case GREATEROREQUAL: numberop(expr_number,>=,?-1:0);
        case NOTEQUAL:       numberop(expr_number,!=,?-1:0);

        case MOD: if(n0&&n1)
        {
            // FIXME: Avoid division by zero
            return (new expr_number(n0->get_i() % n1->get_i()));
        }

        case XOR: if(n0&&n1) return (new expr_number(n0->get_i() ^ n1->get_i()));
        case OR:  if(n0&&n1) return (new expr_number(n0->get_i() | n1->get_i()));
        case AND: if(n0&&n1) return (new expr_number(n0->get_i() & n1->get_i()));
        case qbcSHL: if(n0&&n1) return (new expr_number(n0->get_i() << n1->get_i()));
        case qbcSHR: if(n0&&n1) return (new expr_number(n0->get_i() >> n1->get_i()));

        #undef numberop

        default: break;
    }
    return std::move(*this).expr::optimized();
}

expr* expr_builtin_numeric::optimized() &&
{
    expr_number* n0 =
        params.size() >= 1
        ? dynamic_cast<expr_number*> (&*params[0])
        : 0;
    expr_string* s0 =
        params.size() >= 1
        ? dynamic_cast<expr_string*> (&*params[0])
        : 0;

    switch(token)
    {
        case ABS: if(n0) return (new expr_number(fabsl(n0->get_f())));
        case ATN: if(n0) return (new expr_number(atanl(n0->get_f())));
        case CINT: if(n0) return (new expr_number(n0->get_i(), TypeInt));
        case CLNG: if(n0) return (new expr_number(n0->get_i(), TypeLng));
        case CSNG: if(n0) return (new expr_number(n0->get_f(), TypeSng));
        case CDBL: if(n0) return (new expr_number(n0->get_f(), TypeDbl));
        case COS: if(n0) return (new expr_number(cosl(n0->get_f())));
        case EXP: if(n0) return (new expr_number(expl(n0->get_f())));
        case FIX: if(n0) return (new expr_number(truncl(n0->get_f())));
        case LOG: if(n0) return (new expr_number(logl(n0->get_f())));
        case SQR: if(n0) return (new expr_number(sqrtl(n0->get_f())));
        case TAN: if(n0) return (new expr_number(tanl(n0->get_f())));
        case VAL: if(s0) return (new expr_number(BasVAL(s0->get())));
        default: break;
    }
    return std::move(*this).expr::optimized();
}

TypeP expr_builtin_numeric::GetType() const
{
    switch(token)
    {
        case CINT: return TypeInt;
        case CLNG: return TypeLng;
        case CSNG: return TypeSng;
        case CDBL: return TypeDbl;
        default: break;
    }
    return TypeDbl;
}

expr* expr_builtin_string::optimized() &&
{
    expr_number* n0 =
        params.size() >= 1
        ? dynamic_cast<expr_number*> (&*params[0])
        : 0;

    expr_number* n1 =
        params.size() >= 2
        ? dynamic_cast<expr_number*> (&*params[1])
        : 0;

    expr_string* s0 =
        params.size() >= 1
        ? dynamic_cast<expr_string*> (&*params[0])
        : 0;

#if 0
        /* Pure functions: functions that only depend on their parameter;
         * can be calculated at compile-time. */
        return (token == INSTR
             || token == MID_S
             || token == STRING_S
             || token == HEX_S
             || token == MKD_S
             || token == MKI_S
             || token == MKL_S
             || token == MKS_S
             || token == OCT_S
             || token == SPACE_S
               );
#endif
    switch(token)
    {
        case LTRIM_S: if(s0) return (new expr_string(BasLTRIM(s0->get()))); break;
        case RTRIM_S: if(s0) return (new expr_string(BasRTRIM(s0->get()))); break;
        case LCASE_S: if(s0) return (new expr_string(BasLCASE(s0->get()))); break;
        case UCASE_S: if(s0) return (new expr_string(BasUCASE(s0->get()))); break;

        case STR_S: if(n0) return (new expr_string(BasSTRs(n0->get_f()))); break;
        case CHR_S: if(n0) return (new expr_string(BasCHRs(n0->get_i()))); break;

        case LEFT_S: if(s0 && n1) return (new expr_string(BasLEFTs(s0->get(), n1->get_i()))); break;
        case RIGHT_S: if(s0 && n1) return (new expr_string(BasRIGHTs(s0->get(), n1->get_i()))); break;

        default: break;
    }
    return std::move(*this).expr::optimized();
}

expr_userfun* expr_var::convert_to_functioncall(TypeP type) &&
{
    return new expr_userfun(name, type, std::move(indexes));
}


std::string expr::Compile(ExprCompileDefs) const
{
    return "    /* Compilation of " + typenameof(*this) + " not supported */\n";
}

void expr_string::ForEachSubExpr(const expr_visitor& func) const
{
    expr::ForEachSubExpr(func);
}

void expr_number::ForEachSubExpr(const expr_visitor& func) const
{
    expr::ForEachSubExpr(func);
}

void expr_unary::ForEachSubExpr(const expr_visitor& func) const
{
    func(&*p);
    expr::ForEachSubExpr(func);
}

void expr_binary::ForEachSubExpr(const expr_visitor& func) const
{
    func(&*p0);
    func(&*p1);
    expr::ForEachSubExpr(func);
}

void expr_label::ForEachSubExpr(const expr_visitor& func) const
{
    expr::ForEachSubExpr(func);
}

void expr_userfun::ForEachSubExpr(const expr_visitor& func) const
{
    for(std::size_t a=0; a<params.size(); ++a)
        func(&*params[a], maybe, name, a);
    expr::ForEachSubExpr(func);
}

void expr_builtin_numeric::ForEachSubExpr(const expr_visitor& func) const
{
    for(std::size_t a=0; a<params.size(); ++a)
        func(&*params[a], lvaluemap.size() > a && lvaluemap[a]);
    expr::ForEachSubExpr(func);
}

void expr_builtin_string::ForEachSubExpr(const expr_visitor& func) const
{
    for(std::size_t a=0; a<params.size(); ++a)
        func(&*params[a],
          lvaluemap.size() > a && lvaluemap[a]);
    expr::ForEachSubExpr(func);
}

void expr_caseelse::ForEachSubExpr(const expr_visitor& func) const
{
    expr::ForEachSubExpr(func);
}

void expr_caseis::ForEachSubExpr(const expr_visitor& func) const
{
    func(&*ref);
    expr::ForEachSubExpr(func);
}

void expr_caserange::ForEachSubExpr(const expr_visitor& func) const
{
    func(&*min);
    func(&*max);
    expr::ForEachSubExpr(func);
}

void expr_caseor::ForEachSubExpr(const expr_visitor& func) const
{
    func(&*a);
    func(&*b);
    expr::ForEachSubExpr(func);
}

void expr_var::ForEachSubExpr(const expr_visitor& func) const
{
    for(std::size_t a=0; a<indexes.size(); ++a)
        func(&*indexes[a]);
    // ignore member
    expr::ForEachSubExpr(func);
}

void expr_returnvalueholder::ForEachSubExpr(const expr_visitor& func) const
{
    expr_var::ForEachSubExpr(func);
}

void expr_lubound::ForEachSubExpr(const expr_visitor& func) const
{
    func(&*var);
    func(&*num_index);
    expr::ForEachSubExpr(func);
}

bool expr_string::IsSameAs(const expr& b) const
{
    if(auto e = dynamic_cast<const expr_string*>(&b)) return value == e->value;
    return false;
}
bool expr_number::IsSameAs(const expr& b) const
{
    if(auto e = dynamic_cast<const expr_number*>(&b)) return int_val==e->int_val && float_val==e->float_val;
    return false;
}
bool expr_unary::IsSameAs(const expr& b) const
{
    if(auto e = dynamic_cast<const expr_unary*>(&b)) return token==e->token && p->IsSameAs(*e->p);
    return false;
}
bool expr_binary::IsSameAs(const expr& b) const
{
    if(auto e = dynamic_cast<const expr_binary*>(&b)) return token==e->token && p0->IsSameAs(*e->p0) && p1->IsSameAs(*e->p1);
    return false;
}
bool expr_label::IsSameAs(const expr& b) const
{
    if(auto e = dynamic_cast<const expr_label*>(&b)) return label == e->label;
    return false;
}
bool expr_userfun::IsSameAs(const expr& b) const
{
    return false; // User functions may have side effects
}
bool expr_builtin_numeric::IsSameAs(const expr& b) const
{
    if(auto e = dynamic_cast<const expr_builtin_numeric*>(&b))
    {
        switch(token)
        {
            // Only consider functions that we know don't have side effects
            case ABS: case ATN: case CDBL: case CINT: case CLNG: case COS: case SIN: case CSNG:
            case EXP: case FIX: case INT: case LOG: case SQR: case TAN: case ASC:
            case CVD: case CVI: case CVL: case CVS: case VAL: case CSRLIN:
            case ERL: case ERR: case LEN: case VARPTR: case VARSEG:
                if(params.size() != e->params.size()) return false;
                for(std::size_t a=0; a<params.size(); ++a)
                    if(!params[a]->IsSameAs(*e->params[a])) return false;
                return true;
            default: return false;
        }
    }
    return false;
}
bool expr_builtin_string::IsSameAs(const expr& b) const
{
    if(auto e = dynamic_cast<const expr_builtin_string*>(&b))
    {
        switch(token)
        {
            // Only consider functions that we know don't have side effects
            case CHR_S: case HEX_S: case MKD_S: case MKI_S: case MKL_S: case MKS_S:
            case OCT_S: case SPACE_S: case STR_S: case LCASE_S: case UCASE_S:
            case RTRIM_S: case LTRIM_S: case VARPTR_S: case LEFT_S: case RIGHT_S:
            case STRING_S: case MID_S:
                if(params.size() != e->params.size()) return false;
                for(std::size_t a=0; a<params.size(); ++a)
                    if(!params[a]->IsSameAs(*e->params[a])) return false;
                return true;
            default: return false;
        }
    }
    return false;
}
bool expr_var::IsSameAs(const expr& b) const
{
    if(auto e = dynamic_cast<const expr_var*>(&b))
    {
        if(name != e->name) return false;
        if(hasmember() != e->hasmember()) return false;
        if(hasmember() && !getmember().IsSameAs(e->getmember())) return false;
        if(array_as_whole != e->array_as_whole) return false;
        if(indexes.size() != e->indexes.size()) return false;
        for(std::size_t a=0; a<indexes.size(); ++a)
            if(!indexes[a]->IsSameAs(*e->indexes[a])) return false;
        return true;
    }
    return false;
}
bool expr_lubound::IsSameAs(const expr& b) const
{
    if(auto e = dynamic_cast<const expr_lubound*>(&b)) return token==e->token && var->IsSameAs(*e->var) && num_index->IsSameAs(*e->num_index);
    return false;
}
