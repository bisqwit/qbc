#include <string>
#include <vector>

extern std::vector<std::string> global_data;

extern void Compile(
    const struct stmt* main_codep,
    const std::vector<std::string>& global_data);
