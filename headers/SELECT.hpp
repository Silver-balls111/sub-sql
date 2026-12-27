#pragma once
#include "../headers/ast.hpp"
#include "parser.hpp"
#include <string>
#include <vector>

class SelectParser {
  public:
    SelectParser(Parser &p) : p(p) {}
    SelectStmt select();

  private:
    std::vector<std::string> columnList();
    std::string column();

    Parser &p;
};

void execSelect(SelectStmt select, const table_data_t &schema_table);
