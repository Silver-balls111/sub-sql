#include "../headers/SELECT.hpp"

SelectStmt SelectParser::select() {
    SelectStmt s;
    s.columns = columnList();
    p.match({FROM}, "Expected 'FROM' got " + p.peek().lexeme);
    s.table_name = p.table();
    while (p.match({SEMICOLON})) {
    }
    return s;
}

std::string SelectParser::column() {
    p.match({IDENTIFIER, STAR}, "Expected column name got " + p.peek().lexeme +
                                    " after " + p.previous().lexeme);
    return p.previous().lexeme;
}

std::vector<std::string> SelectParser::columnList() {
    std::vector<std::string> columns;
    columns.push_back(column());
    while (p.match({COMMA})) {
        columns.push_back(column());
    }
    return columns;
}


