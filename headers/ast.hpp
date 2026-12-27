#pragma once
#include "token.hpp"
#include <string>
#include <vector>

struct SelectStmt {
    std::vector<std::string> columns;
    std::string table_name;
};

struct CreateStmt {
    std::vector<std::string> columns;
    std::vector<TokenType> types;
    std::string table_name;
};
