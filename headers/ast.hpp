#pragma once
#include "token.hpp"
#include <optional>
#include <string>
#include <vector>

struct WhereStmt {
    std::vector<std::string> columns;
    std::vector<TokenType> relational_op;
    std::vector<Token> data;
    std::vector<TokenType> logical_op;
};

struct SelectStmt {
    std::vector<std::string> columns;
    std::string table_name;
    std::optional<WhereStmt> where;
};

struct CreateStmt {
    std::vector<std::string> columns;
    std::vector<TokenType> types;
    std::string table_name;
};
