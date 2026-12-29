#include "../headers/CREATE.hpp"

CreateStmt CreateParser::create() {
    CreateStmt c;
    p.match({TABLE}, "'TABLE'");
    c.table_name = p.tableName();
    p.match({LEFT_PARAN}, "'('");
    c.columns.push_back(p.columnName());
    c.types.push_back(columnType());
    while (p.match({COMMA})) {
        c.columns.push_back(p.columnName());
        c.types.push_back(columnType());
    }
    p.match({RIGHT_PARAN}, "')'");
    return c;
}

TokenType CreateParser::columnType() {
    p.match({INT_T, REAL_T, TEXT_T, BLOB_T}, "type name");
    return p.previous().type;
}
