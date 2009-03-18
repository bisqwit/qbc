#include <cstdio>
#include <cctype>
#include <algorithm>
#include <functional>

#include "assert.h"

#include "binding.hh"
#include "basfun.hh"
#include "typenameof.hh"
#include "compile.hh"
#include "dprintf.hh"

static char DefVarType[26+1] = "!!!!!!!!!!!!!!!!!!!!!!!!!!"; // = DEFSNG A-Z
static bool DynamicMode = false;
static ScopeP RootScope = new Scope;
static ScopeP CurrentScope = RootScope;
static std::string CurrentSubBaseName;

void SetDefVarType(char begin, char end, char type)
{
    begin = std::toupper(begin);
    end   = std::toupper(end);
    
    if(begin > end) { std::swap(begin, end); }
    
    /* TODO */
    fprintf(stderr, "DEF-%c characters %c-%c\n", type, begin, end);
    
    while(begin<=end)
        DefVarType[begin++ - 'A'] = type;
}

void SetMetaDynamic()
{
    fprintf(stderr, "Meta $DYNAMIC\n");
    DynamicMode = true;
}

void SetMetaStatic()
{
    fprintf(stderr, "Meta $STATIC\n");
    DynamicMode = false;
}

bool IsMetaDynamic() { return DynamicMode; }

char HasTypeSuffix(const std::string& varname)
{
    if(varname.empty()) return 0;
    char lastchar = varname[varname.size() - 1];
    switch(lastchar)
    {
        case '%':
        case '!':
        case '&':
        case '#':
        case '$': return lastchar;
    }
    return 0;
}
char CalcTypeSuffix(const std::string& name)
{
    char suff = HasTypeSuffix(name);
    if(!suff) suff = DefVarType[ toupper(name[0]) - 'A' ];
    return suff;
}

std::string StripTypeSuffix(const std::string& varname)
{
    return std::string(varname.begin(),
                       varname.end() - (HasTypeSuffix(varname) ? 1 : 0));
}

TypeP CreateTypeTemplate(const std::string& name)
{
    TypeP result;
    if(name.empty()) return result;
    
    char suff = CalcTypeSuffix(name);
    switch(suff)
    {
        case '%': result = new TypeInfo(*TypeInt); break;
        case '!': result = new TypeInfo(*TypeSng); break;
        case '#': result = new TypeInfo(*TypeDbl); break;
        case '&': result = new TypeInfo(*TypeLng); break;
        case '$': result = new TypeInfo(*TypeStr); break;
    }
    return result;
}

template<typename T>
static void ForEachScope(const T& t)
{
    t(*CurrentScope);
    if(&*CurrentScope != &*RootScope) t(*RootScope);
}

const ScopeP& GetCurrentScope()
{
    return CurrentScope;
}

const ScopeP& GetRootScope()
{
    return RootScope;
}

long double DeclareAsLabelInCurrentScope(const std::string& varname, bool is_definition)
{
    static long double LabelCounter = 0.5;
    
    try {
        /* Find from an existing scope */
        ForEachScope( [&varname] (const Scope& scope)
        {
            hash_map<std::string, long double>::const_iterator
                i = scope.labelnames.find(varname);
            if(i != scope.labelnames.end())
            {
                //if(&scope == &*RootScope && __ctx(is_definition)) throw (long double)-1;
                throw i->second;
            }
        });
    }
    catch(long double res)
    {
        return res;
    }
    CurrentScope->labelnames[varname] = LabelCounter;
    CurrentScope->labels[LabelCounter].defined = false;
    return LabelCounter++;
}

bool AnchorLabelHere(const long double l)
{
    /* Find from an existing scope */
    try {
        ForEachScope( [l] (Scope& scope)
        {
            std::map<long double, LabelDef>::iterator
                i = scope.labels.find(l);
            if(i != scope.labels.end())
            {
                if(i->second.defined)
                {
                    dprintf(dp_declare, "Label %Lg already defined\n", i->first);
                    throw false;
                }
                i->second.defined = true;
                i->second.dataptr = global_data.size();
                throw true;
            }
        });
    }
    catch(bool res)
    {
        return res;
    }
    LabelDef& def = CurrentScope->labels[l];
#ifdef BINDING_DEBUG
    dprintf(dp_declare, "Defining label %Lg\n", l);
#endif
    def.defined = true;
    def.dataptr = global_data.size();
    return true;
}

UtypeP FindUserType(const std::string& name)
{
    const std::string basename = BasUCASE(StripTypeSuffix(name));
    
    try
    {
        ForEachScope( [&basename] (const Scope& scope)
        {
            hash_map<std::string, UtypeP>::const_iterator
                i = scope.types.find(basename);
            if(i != scope.types.end())
            {
                throw i->second;
            }
        });
    } catch(UtypeP p) { return p; }
    
    return (UserType*)0;
}

bool DefineUserType(const std::string& name, UtypeP type)
{
    if(FindUserType(name)) return false;

    const std::string basename = BasUCASE(StripTypeSuffix(name));
    
    ScopeP scope = GetRootScope();
    
    scope->types[basename] = type;
    
    return true;
}

exprp FindConstant(const std::string& name)
{
    const std::string basename = BasUCASE(StripTypeSuffix(name));
    
    try
    {
        ForEachScope( [&basename] (const Scope& scope)
        {
            hash_map<std::string, exprp>::const_iterator
                i = scope.constants.find(basename);
            if(i != scope.constants.end())
            {
                throw i->second;
            }
        });
    } catch(exprp p) { return p; }
    
    return (expr*)0;
}

int DefineConstant(const std::string& name, exprp p)
{
    const std::string basename = BasUCASE(StripTypeSuffix(name));
    
    try
    {
        ForEachScope( [&basename] (const Scope& scope)
        {
            hash_map<std::string, TypeFlagSet>::const_iterator
                i = scope.usage.find(basename);
            if(i != scope.usage.end())
            {
                const TypeFlagSet& tf = i->second;
                if(tf.is_scalar || tf.is_const || tf.is_subroutine) throw 0;
            }
        });
    } catch(int b) { return b; }
    
    ScopeP scope = GetCurrentScope();
    
    if(HasTypeSuffix(name))
    {
        TypeP target_type = CreateTypeTemplate(name);
        TypeP orig_type   = p->GetType();
        if(*target_type != *orig_type)
        {
            switch(target_type->Type)
            {
                case TypeInfo::String:
                {
                    /* If the target type is String, and the expression
                     * is not a String, there's nothing we can do to make
                     * it a String.
                     */
                    return -1;
                }
                /* With numeric types, we can delegate the work to these functions. */
                case TypeInfo::Integer: p = new expr_builtin_numeric(CINT, p); break;
                case TypeInfo::Single:  p = new expr_builtin_numeric(CSNG, p); break;
                case TypeInfo::Double:  p = new expr_builtin_numeric(CDBL, p); break;
                case TypeInfo::Long:    p = new expr_builtin_numeric(CLNG, p); break;
                /* If the functions comply, they will return a const, which we check
                 * below. If there's a type mismatch, they will not return a const.
                 */
                default: break;
            }
            p = p->optimized();
            if(!p->is_const()) return -1;
        }
    }
    scope->constants[basename] = p;
    scope->usage[basename].is_const = true;
    
    return 1;
}

template<typename Lambda1, typename Lambda2>
static const VarContext VarFinder
    (const std::string& name,
      Lambda1
    //reference_closure<int, const TypeFlagSet&>
       const & CheckTypeInfo, /* return values:
                               *    1 = matches rule (definition)
                               *    2 = matches rule (global)
                               *    3 = matches both
                               */
       Lambda2
    //reference_closure<const ScopeVarListType&, const Scope::ScopeDef&>
       const & GetList
    )
{
    const std::string basename = BasUCASE(StripTypeSuffix(name));
    
    VarContext result;
    result.is_global = false;
    
    ScopeP scope = GetCurrentScope();

recheck_context:
    hash_map<std::string, TypeFlagSet>::const_iterator
        i = scope->usage.find(basename);
    if(i != scope->usage.end())
    {
        const TypeFlagSet& tf = i->second;
        switch(CheckTypeInfo(i->second))
        {
            case 1: case 3:
                goto found_context;
            case 2:
                ScopeP root = GetRootScope();
                if(&*scope != &*root)
                {
                    scope = root;
                    result.is_global = true;
                    goto recheck_context;
                }
                goto found_context;
        }
    }
    scope = (Scope*)0;
found_context:
    if(scope)
    {
        const ScopeVarListType* c = 0;
        char typesuffix = HasTypeSuffix(name);
    recheck_typesuffix:
        switch(typesuffix)
        {
            case '%': c = &GetList(scope->Int); break;
            case '!': c = &GetList(scope->Single); break;
            case '#': c = &GetList(scope->Double); break;
            case '&': c = &GetList(scope->Long); break;
            case '$': c = &GetList(scope->String); break;
            default: c =  &GetList(scope->Utype); break;
        }
        ScopeVarListType::const_iterator j = c->find(basename);
        if(j != c->end())
        {
            result.info = j->second;
        }
        else if(!typesuffix)
        {
            /*
             FIXME: First check explicitly typed variables
            */
            typesuffix = DefVarType[ toupper(name[0]) - 'A' ];
            goto recheck_typesuffix;
        }
    }
    return result;
}

VarContext FindScalarType(const std::string& name)
{
    return VarFinder(
        name,
        [] (const TypeFlagSet& set)
        {
            return set.is_scalar*1 + set.is_global_scalar*2;
        },
        
        [] (const Scope::ScopeDef& set) -> const ScopeVarListType&
        {
            return set.scalars;
        }
    );
}

VarContext FindArrayType(const std::string& name)
{
    return VarFinder(
        name,
        [] (const TypeFlagSet& set)
        {
            return set.is_array*1 + set.is_global_array*2;
        },
        
        [] (const Scope::ScopeDef& set) -> const ScopeVarListType&
        {
            return set.arrays;
        }
    );
}

TypeP ImplicitlyDefineScalar(const std::string& name, bool is_static, bool is_shared)
{
#ifdef BINDING_DEBUG
    dprintf(dp_declare, "Implicit scalar: %s\n", name.c_str());
#endif
    TypeP type = CreateTypeTemplate(name);
    return ExplicitlyDefine(name, type, is_static, is_shared, true);
}

TypeP ImplicitlyDefineArray(const std::string& name,
                            unsigned num_dimensions,
                            long starting_index,
                            unsigned ending_index,
                            bool is_static,
                            bool is_shared)
{
#ifdef BINDING_DEBUG
    dprintf(dp_declare, "Implicit array: %s\n", name.c_str());
#endif
    TypeP type = CreateTypeTemplate(name);
    type->dimensions.resize(num_dimensions,
                            std::make_pair((long)(starting_index),
                                           (unsigned)(ending_index-starting_index+1))
                           );
    return ExplicitlyDefine(name, type, is_static, is_shared, true);
}

TypeP ExplicitlyDefine(const std::string& name, TypeP type,
                       bool is_static,
                       bool is_shared,
                       bool was_implicit)
{
    ctxp res = ExplicitlyDefine_C(name,type,is_static,is_shared, was_implicit);
    if(!res)return 0;
    return res->type;
}

ctxp ExplicitlyDefine_C(const std::string& name, TypeP type,
                        bool is_static,
                        bool is_shared,
                        bool was_implicit)
{
    const std::string basename = BasUCASE(StripTypeSuffix(name));
    
#ifdef BINDING_DEBUG
    dprintf(dp_declare, "Defining '%s' as '%s'%s%s\n",
        name.c_str(),
        type->Dump().c_str(),
        is_static ? " (static)":"",
        is_shared ? " (shared)":""
    );
#endif
    
    bool is_array = type->is_array();
    if(is_array)
    {
        if(FindArrayType(name)) { return 0; }
    }
    else
    {
        if(FindScalarType(name)) { return 0; }
    }

    // If it's a const or a subroutine in any scope, bail out
    try
    {
        ForEachScope( [&basename,is_array] (const Scope& scope)
        {
            hash_map<std::string, TypeFlagSet>::const_iterator
                i = scope.usage.find(basename);
            if(i != scope.usage.end())
            {
                const TypeFlagSet& tf = i->second;
                if(tf.is_subroutine) throw false;
                if(!is_array && tf.is_const) throw false;
            }
        });
    } catch(bool b) { return 0; }
    
    ScopeP scope = GetCurrentScope();

    ctxp context = new VarContextDef;
    context->type      = type;
    context->is_static = is_static;
    context->is_shared = is_shared;
    
    if(is_array)
    {
        if(was_implicit)
        {
            if(type->arraytype != TypeInfo::ParamArray)
                type->arraytype = DynamicMode ? TypeInfo::DynamicArray : TypeInfo::StaticArray;
        }
        scope->usage[basename].is_array  = true;
        
        if(is_shared) scope->usage[basename].is_global_array = true;
    }
    else
    {
        scope->usage[basename].is_scalar = true;
        
        if(is_shared) scope->usage[basename].is_global_scalar = true;
    }
    
    auto definer = [&basename,context,is_array] (Scope::ScopeDef& d)
      {
          (is_array ? d.arrays : d.scalars) [basename] = context;
      };
    
    switch(type->Type)
    {
        case TypeInfo::Integer:  definer(scope->Int); break;
        case TypeInfo::Single:   definer(scope->Single); break;
        case TypeInfo::Double:   definer(scope->Double); break;
        case TypeInfo::Long:     definer(scope->Long); break;
        case TypeInfo::String:   definer(scope->String); break;
        case TypeInfo::UserType: definer(scope->Utype); break;
    }
    if(!HasTypeSuffix(name))
        definer(scope->Utype); /* Explicit type: Add to Utypes,
                                * so that it is matched when type suffix
                                * is omitted.
                                */
    return context;
}

SubFuncP DefineSubFunc(bool is_declare,
                       const std::string& name,
                       TypeP returntype,
                       const std::vector<SubRoutine::ParamSpec>& params)
{
    const std::string basename = BasUCASE(StripTypeSuffix(name));
    
    ScopeP scope = GetRootScope();
    TypeFlagSet& typeset = scope->usage[basename];
    
    bool first_def = !typeset.is_subroutine;
    
    // Not first definition?
    if(!first_def)
    {
        if(is_declare) return 0;        // DECLARE should be the first mention!
        if(typeset.has_body) return 0;  // Anything is useless after the sub has a body
    }
    
    if(typeset.is_const || typeset.is_scalar) return 0;
    
    if(!returntype && HasTypeSuffix(name)) return 0; // TODO: Should be caught by parser
    
    typeset.is_subroutine = true;
    
    SubFuncP& sub = scope->subroutines[basename];
    if(!sub) sub = new SubRoutine;
    
    if(first_def)
    {
        sub->returntype = returntype;
        sub->params     = params;
    }
    else
    {
        /* Check that the return type still matches */
        if(!returntype != !sub->returntype
        || (returntype && *sub->returntype  != *returntype))
        {
            fprintf(stderr, "Return type not matching\n");
            return 0;
        }
        
        /* Check that the parameter types still match */
        for(unsigned a=0; a<params.size(); ++a)
        {
            if(params[a].passconvention != sub->params[a].passconvention)
            {
                fprintf(stderr, "Param %u: Passing convention does not match?\n", a);
                return 0;
            }
            if(!params[a].type)
            {
                fprintf(stderr, "Param %u: No type?\n", a);
                return 0;
            }
            
            if(!sub->params[a].type)
            {
                fprintf(stderr, "Param %u refined as %s\n", a, params[a].type->Dump().c_str());
                sub->params[a].type = params[a].type;
            }
            else if(*params[a].type != *sub->params[a].type)
            {
                fprintf(stderr, "Param %u: Type mismatch? (%s vs %s)\n", a,
                    sub->params[a].type->Dump().c_str(),
                    params[a].type->Dump().c_str());
                return 0;
            }
        }
    }
    
    for(unsigned a=0; a<params.size(); ++a)
    {
        const std::string oldname = sub->params[a].name;
        
        sub->params[a].name = BasUCASE(StripTypeSuffix(params[a].name));

        if(!first_def && oldname != sub->params[a].name)
        {
            fprintf(stderr, "Warning: Param %u name changed from %s to %s\n",
                a,
                oldname.c_str(),
                sub->params[a].name.c_str());
        }
    }

    if(!is_declare)
    {
        /* Check for duplicate parameter names */
        hash_set<std::string> names;
        for(unsigned a=0; a<params.size(); ++a)
        {
            const std::string& name = sub->params[a].name;
            if(names.find(name) != names.end()) return 0;
            names.insert(name);
        }
    }
    return sub;
}

template<typename T>
static void ImportSubScope(ScopeP& subscope, ScopeVarListType& tab, const T& act)
{
    for(typename ScopeVarListType::const_iterator
        i = tab.begin(); i != tab.end(); ++i)
    {
        if(i->second->is_shared)
        {
            act(subscope->usage[i->first]);
        }
    }
}

static void ImportSubScope(ScopeP& subscope, Scope::ScopeDef& def)
{
    ImportSubScope(subscope, def.scalars,
        [] (TypeFlagSet& s) { s.is_global_scalar=true; } );

    ImportSubScope(subscope, def.arrays,
        [] (TypeFlagSet& s) { s.is_global_array=true; } );
}

class SubParamUsageAnalyzer: public stmt_visitor, public expr_visitor
{
private:
    SubFuncP sub;
    SubParamUsageReport* report;
    SubFuncP callee_func;
    unsigned callee_param;
private:
    void AnalyzeExpr(exprp expr, tristate write_target)
    {
        if(!expr) return;
        
        if(!write_target.is_false())
        {
            /* Maybe or definitely a write target */
            
            if(expr_var* var = dynamic_cast<expr_var*> (&*expr))
            {
                const std::string& name = var->getname();
                
                VarContext ctx = var->isarray()
                    ? FindArrayType(name)
                    : FindScalarType(name);

                dprintf(dp_param_tracking, "Write into '%s'%s\n", name.c_str(),
                    write_target.is_maybe() ? " (maybe)" : "");
                
                if(!ctx)
                {
                    dprintf(dp_param_tracking, "- Just what is '%s' anyway?\n", name.c_str());
                }
                else
                {
                    if(ctx.info->param_index >= 0)
                    {
                        unsigned a = ctx.info->param_index;
                        
                        if(write_target.is_maybe())
                        {
                            dprintf(dp_param_tracking, "- Param %u passed to %p[%u]\n", a,
                                &*callee_func, callee_param);
                            std::pair<SubFuncP, unsigned> data(callee_func, callee_param);
                            report->report[a].PassedAsParam.insert(data);
                        }
                        else
                        {
                            dprintf(dp_param_tracking, "- Param %u written to\n", a);
                            report->report[a].AssignedTo = true;
                        }
                    }
                }
            }
        }
        expr->ForEachSubExpr(*this);
    }
    void AnalyzeCode(stmtp stmt)
    {
        if(!stmt) return;
        
        stmt->ForEachSubStmt(*this);
        stmt->ForEachSubExpr(*this);
    }
    virtual void set_func_call(const std::string& name, unsigned param_index)
    {
        callee_func  = FindSubFunc(name);
        callee_param = param_index;
    }
protected:
    virtual void stmt_visit(stmtp s)
    {
        AnalyzeCode(s);
    }
    virtual void expr_visit(exprp e, tristate write_target)
    {
        AnalyzeExpr(e, write_target);
    }
public:
    void run_func(SubFuncP subp)
    {
        sub = subp;
        report = &sub->params_usage;
        
        report->report.clear();
        report->report.resize(sub->params.size());
        
        AnalyzeCode(subp->code);
    }
};

void EnterSubFuncScope(const std::string& name)
{
    const std::string basename = BasUCASE(StripTypeSuffix(name));
    ScopeP rootscope = GetRootScope();
    assert(&*GetCurrentScope() == &*rootscope);
    
    fprintf(stderr, "Enter sub '%s' (%s)\n", name.c_str(), basename.c_str());
    
    TypeFlagSet& typeset = rootscope->usage[basename];
    assert(typeset.is_subroutine);
    assert(!typeset.has_body);
    assert(CurrentSubBaseName.empty());
    
    CurrentSubBaseName = basename;
    
    SubFuncP subdata = rootscope->subroutines[basename];
    
    typeset.has_body = true;
    
    ScopeP& subscope =
        rootscope->subroutines[basename]->sub_scope = new Scope;
    
    ImportSubScope(subscope, rootscope->Utype);
    ImportSubScope(subscope, rootscope->Int);
    ImportSubScope(subscope, rootscope->Single);
    ImportSubScope(subscope, rootscope->Double);
    ImportSubScope(subscope, rootscope->Long);
    ImportSubScope(subscope, rootscope->String);
    
    CurrentScope = subscope;
    
    for(unsigned a=0; a<subdata->params.size(); ++a)
    {
        const SubRoutine::ParamSpec& p = subdata->params[a];
        // name, type.. ignore passconvention
        ctxp ctx = ExplicitlyDefine_C(p.name, p.type, false, false);
        ctx->param_index = a;
    }
    /* TODO: Should probably also add the return value to the scope,
     * if it's a DEF-FN or a FUNCTION.
     */
}

void ExitSubFuncScope(const std::string& name, stmtp code)
{
    const std::string basename = BasUCASE(StripTypeSuffix(name));
    ScopeP rootscope = GetRootScope();
    ScopeP curscope = GetCurrentScope();
    assert(&*curscope != &*rootscope);
    assert(basename == CurrentSubBaseName);
    
    fprintf(stderr, "Exiting sub '%s' (%s)\n", name.c_str(), basename.c_str());
    
    assert(rootscope->subroutines.find(basename) != rootscope->subroutines.end());
    assert(rootscope->subroutines[basename]);

    SubFuncP sub = rootscope->subroutines[basename];
    sub->code = code;
    
    CurrentScope = rootscope;
    CurrentSubBaseName.clear();
}

SubFuncP FindSubFunc(const std::string& name)
{
    const std::string basename = BasUCASE(StripTypeSuffix(name));
    
    ScopeP rootscope = GetRootScope();
    if(rootscope->usage[basename].is_subroutine)
        return rootscope->subroutines[basename];
    
    return 0;
}

const std::string GetCurrentSubBaseName()
{
    return CurrentSubBaseName;
}

void AnalyzeSubParamUsage()
{
    ScopeP old_scope = CurrentScope;
    
    { SubParamUsageAnalyzer analyzer;
    for(hash_map<std::string, SubFuncP>::const_iterator
        i = RootScope->subroutines.begin();
        i != RootScope->subroutines.end();
        ++i)
    {
        CurrentScope = i->second->sub_scope;
        analyzer.run_func(i->second);
    } }

    /* Optimisticly assume parameters are not modified */
    for(hash_map<std::string, SubFuncP>::const_iterator
        i = RootScope->subroutines.begin();
        i != RootScope->subroutines.end();
        ++i)
    {
        SubRoutine& sub = *i->second;
        for(unsigned a=0; a<sub.params.size(); ++a)
            sub.params[a].was_modified = false;
    }
    
    for(;;)
    {
        bool changes = false;
        for(hash_map<std::string, SubFuncP>::const_iterator
            i = RootScope->subroutines.begin();
            i != RootScope->subroutines.end();
            ++i)
        {
            const std::string& subname = i->first;
            SubRoutine& sub = *i->second;
            dprintf(dp_param_tracking, "Checking sub %s\n", subname.c_str());
            
            for(unsigned a=0; a<sub.params_usage.report.size(); ++a)
            {
                if(sub.params[a].was_modified) continue;
                
                SubParamUsageReport::ParamUsage& param_report
                    = sub.params_usage.report[a];
                if(param_report.AssignedTo)
                {
                    dprintf(dp_param_tracking, "%s:%u was modified (assign)\n", subname.c_str(), a);
                    sub.params[a].was_modified = true;
                    changes = true;
                }
                else
                {
                    for(std::set<std::pair<SubFuncP, unsigned/*param index*/> >
                        ::const_iterator i = param_report.PassedAsParam.begin();
                                         i != param_report.PassedAsParam.end();
                                         ++i)
                    {
                        if(i->first->params[i->second].was_modified)
                        {
                            dprintf(dp_param_tracking, "%s:%u was modified (proxy)\n",
                                subname.c_str(), a);
                            
                            sub.params[a].was_modified = true;
                            changes = true;
                        }
                    }
                }
            }
        }
        if(!changes) break;
    }
    SetCurrentScope(old_scope);
}

void SetCurrentScope(ScopeP scope)
{
    CurrentScope = scope;
}
