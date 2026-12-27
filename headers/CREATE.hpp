#pragma once
#include "../headers/ast.hpp"
#include "parser.hpp"

class CreateParser {
  public:
    CreateParser(Parser &p) : p(p) {}
    CreateStmt create();

  private:
    std::string columnName();
    TokenType columnType();

    Parser &p;
};

void execCreate(CreateStmt create);
