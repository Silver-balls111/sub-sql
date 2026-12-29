#include "../headers/SELECT.hpp"
#include "../headers/WHERE.hpp"
#include "../headers/ast.hpp"
#include "../headers/error.hpp"
#include "../headers/helpers.hpp"
#include "../headers/lexer.hpp"
#include "../headers/parser.hpp"
#include "../headers/tables.hpp"
#include <cstdint>

SelectStmt SelectParser::select() {
    SelectStmt s;
    s.columns = columnList();
    p.match({FROM}, "Expected 'FROM' got " + p.peek().lexeme);
    s.table_name = p.tableName();
    s.where = {};
    if (p.match({WHERE})) {
        WhereParser wp(p);
        s.where = wp.where();
    }
    while (p.match({SEMICOLON})) {
    }
    return s;
}

std::string SelectParser::column() {
    p.match({IDENTIFIER, STAR}, "column name");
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

void execSelect(SelectStmt select_stmt, const table_data_t &schema_table) {
    if (select_stmt.table_name == "sqlite_schema") {
        // NOTE: support will be added later
    }

    std::uint32_t root_page{0};
    std::size_t i{};
    for (; i < schema_table.size(); ++i) {
        if (std::get<std::string>(schema_table[i][2]) ==
            select_stmt.table_name) {
            // root_page wont exceed u32 but sqlite only has i64, so intentional
            // narrowing
            root_page = static_cast<std::uint32_t>(
                std::get<std::uint64_t>(schema_table[i][3]));
            break;
        }
    }
    if (!root_page) {
        Error::error("No such table: " + select_stmt.table_name);
        return;
    }

    std::string schema = std::get<std::string>(schema_table[i][4]);
    auto tokens = lex(schema);
    auto ast = parse(tokens);
    CreateStmt *create_stmt = std::get_if<CreateStmt>(&ast);
    // shouldn't be true for a proper db but well better than being sorry later
    if (Error::had_error || !create_stmt) {
        Error::parserError("Invalid schema in sqlite_schema table for table: " +
                           select_stmt.table_name);
        return;
    }

    // max number of columns is u16.
    std::vector<std::uint16_t> idxs;
    bool skip{false};
    for (const auto &column : select_stmt.columns) {
        if (column == "*") {
            skip = true;
            continue;
        }
        auto it = std::ranges::find(create_stmt->columns, column);
        if (it == create_stmt->columns.end()) {
            Error::error("No such column: " + column);
            return;
        }
        idxs.push_back(it - create_stmt->columns.begin());
    }
    auto data = readTable(root_page);
    if (skip)
        printTable(data);
    else
        printTable(data, idxs);
}
