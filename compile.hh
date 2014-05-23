#include <string>
#include <vector>
#include <iostream>

extern std::vector<std::string> global_data;

extern void Compile(
    std::ostream& output,
    const struct stmt* main_codep,
    const std::vector<std::string>& global_data);
