#include "../headers/WHERE.hpp"

WhereStmt WhereParser::where() {
    WhereStmt w;
    bool first_run{true};
    while (p.match({AND, OR}) || first_run) {
        if (!first_run)
            w.logical_op.push_back(p.previous().type);
        w.columns.push_back(p.columnName());
        w.relational_op.push_back(relationalOp());
        w.data.push_back(data());
        first_run = false;
    }
    return w;
}

TokenType WhereParser::relationalOp() {
    p.match({EQUAL, NOT_EQUAL, LESS, LESS_EQUAL, GREATER, GREATER_EQUAL},
            "relational operator");
    return p.previous().type;
}

Token WhereParser::data() {
    p.match({INT, TEXT, REAL, BLOB}, "literal value");
    return p.previous();
}
