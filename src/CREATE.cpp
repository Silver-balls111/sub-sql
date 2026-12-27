#include "../headers/CREATE.hpp"

CreateStmt CreateParser::create() {
    CreateStmt c;
    p.match({TABLE}, "Expected 'TABLE' got " + p.peek().lexeme);
    c.table_name = p.table();
    p.match({LEFT_PARAN}, "Expected '(' got " + p.peek().lexeme);
    c.columns.push_back(columnName());
    c.types.push_back(columnType());
    while (p.match({COMMA})) {
        c.columns.push_back(columnName());
        c.types.push_back(columnType());
    }
    p.match({RIGHT_PARAN}, "Expected ')' got " + p.peek().lexeme);
    return c;
}

std::string CreateParser::columnName() {
    p.match({IDENTIFIER}, "Expected column name got " + p.peek().lexeme +
                              " after " + p.previous().lexeme);
    return p.previous().lexeme;
}

TokenType CreateParser::columnType() {
    p.match({INT, REAL, TEXT, BLOB}, "Expected type name got " +
                                         p.peek().lexeme + " after " +
                                         p.previous().lexeme);
    return p.previous().type;
}
