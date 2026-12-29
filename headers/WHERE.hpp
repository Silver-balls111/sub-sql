#pragma once
#include "../headers/ast.hpp"
#include "parser.hpp"

class WhereParser {
  public:
    WhereParser(Parser &p) : p(p) {}
    WhereStmt where();

  private:
    TokenType relationalOp();
    Token data();

    Parser &p;
};
