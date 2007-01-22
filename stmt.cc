#include <iostream>
#include "typenameof.hh"
#include "stmt.hh"

stmt::stmt()
{
}
stmt::~stmt()
{
}

void stmt::Compile(const Scope& scope)
{
    std::cout << "    /* Compilation of "
              << typenameof(*this)
              << " not supported */\n";
}
