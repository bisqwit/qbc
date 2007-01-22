#include <string>
#include <vector>

#include "autoptr"

extern std::vector<std::string> global_data;

extern void Compile(
    autoptr<struct stmt> main_codep,
    const std::vector<std::string>& global_data);
