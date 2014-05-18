#ifndef bqtBindingQbHH
#define bqtBindingQbHH

#include <string>

#include "symtables.hh"
#include "stmt.hh"

/* Used by lexer */
void SetDefVarType(char begin, char end, char type);
void SetMetaDynamic();
void SetMetaStatic();

bool IsMetaDynamic();

/* Used by parser */
bool  HasTypeSuffix(const std::string& varname);
std::string CalcTypeSuffix(const std::string& varname, bool force);
std::string StripTypeSuffix(const std::string& varname);
TypeInfo TypeSuffixIntoType(const std::string& type);
std::string TypeIntoTypeSuffix(const TypeInfo& type);

Scope* GetRootScope();
Scope* GetCurrentScope();

std::string DeclareAsLabelInCurrentScope(const std::string& varname, bool is_definition);
bool AnchorLabelHere(const std::string& which);

struct VarContext
{
    // Pointer to the definition. nullptr = not defined.
    const VarContextDef* info;

    // True if it's imported using SHARED
    bool is_global;

    VarContext(): info(),is_global(false) {}

    operator bool() const { return info != nullptr; }
};

const UserType* FindUserType(const std::string& name);
bool DefineUserType(const std::string& name, UtypeP type);

// Creates a type template for the use by DIM and Implicit definitions.
// Uses the type suffix to initialize the "Type" field. Leaves other fields at default.
TypeP CreateTypeTemplate(const std::string& name);

expr* FindConstant(const std::string& name, bool duplicate_it);
int DefineConstant(const std::string& name, exprp&& p); // 1=ok, 0=dupdef, -1=typemismatch

// Check if the identifier has been defined (match_arrays if match arrays only, false if scalars only)
VarContext FindVariableFromScope(const std::string& name, bool match_arrays); // typesuffix optionally permitted

TypeP ImplicitlyDefineScalar(const std::string& name,
                             bool is_static=false,
                             bool is_shared=false,
                             TypeP type = nullptr); // typesuffix optionally allowed
TypeP ImplicitlyDefineArray(const std::string& name,
                            unsigned num_dimensions,
                            long starting_index,
                            unsigned ending_index,
                            bool is_static=false,
                            bool is_shared=false,
                            TypeP type = nullptr); // typesuffix optionally allowed

// The DIM statement.
const VarContextDef* ExplicitlyDefine_C(const std::string& name, TypeP type,
                                        bool is_static, bool is_shared,
                                        bool was_implicit = false,
                                        int param_index = -1
                                       );
TypeP ExplicitlyDefine(const std::string& name, TypeP type,
                       bool is_static, bool is_shared,
                       bool was_implicit = false);

// The same SUB/FUNCTION can have a DECLARE and a definition call.
const SubRoutine* DefineSubFunc(bool is_declare,
                                const std::string& name,
                                TypeP returntype,
                                const std::vector<SubRoutine::ParamSpec>& params,
                                bool is_static = false,
                                int callconvention = 0,
                                const std::string& linkername = ""
                               );
const SubRoutine* FindSubFunc(const std::string& name);

void EnterSubFuncScope(const std::string& name, bool everything_is_shared);
void ExitSubFuncScope(const std::string& name, stmtp&& code);
void SetCurrentScope(Scope* scope);
const std::string GetCurrentSubBaseName();

void SubScopeImportSharedVariable(const std::string& name, TypeP type, bool is_array);

void AnalyzeSubParamUsage();


/* Note: Array definition may fail if a SUB/FUNCTION exists by the same name.
 *       Scalar definition may fail if a CONST exists by the same name.
 *       Scalar definition may fail if a SUB/FUNCTION exists by the same name.
 *
 *       CONST definition may fail if a scalar exists by the same name.
 *       CONST definition may fail if a SUB/FUNCTION exists by the same name.
 *
 * Array definition will always check the $DYNAMIC state, but never allow redefinition.
 *
 */

#endif
