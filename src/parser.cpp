#include "../headers/parser.hpp"
#include "../headers/error.hpp"
#include <exception>

auto Parser::parse() -> std::expected<std::variant<SelectStmt>, int> {
    try{
        return statement();
    } catch (...){
        return std::unexpected(1);
    }
}

auto Parser::statement() -> std::variant<SelectStmt> {
    Token t = advance();
    std::variant<SelectStmt> stmt;
    // clang-format off
    switch (t.type) {
    case SELECT: stmt = Select(); break;
    default: {
        Error::parserError("Unexpected keyword " + t.lexeme + " at start."); 
        throw std::exception();
    } 
    }
    // clang-format on
    return stmt;
}

SelectStmt Parser::Select() {
    SelectStmt s;
    s.columns = columnList();
    if (!match({FROM})) {
        Error::parserError("Expected 'FROM' got " + peek().lexeme);
        throw std::exception();
    }
    s.table_name = table();
    while (match({SEMICOLON})) {
    }
    return s;
}

std::vector<std::string> Parser::columnList() {
    std::vector<std::string> columns;
    columns.push_back(column());
    while (match({COMMA})) {
        columns.push_back(column());
    }
    return columns;
}

std::string Parser::column() {
    if (!match({IDENTIFIER, STAR})) {
        Error::parserError("Expected column name got " + peek().lexeme + " after " +
                           previous().lexeme);
        throw std::exception();
    }
    return previous().lexeme;
}

std::string Parser::table() {
    if (!match({IDENTIFIER})){
        Error::parserError("Expected table name got " + peek().lexeme + "after " + 
                           previous().lexeme);
        throw std::exception();
    }
    return previous().lexeme;
}

bool Parser::match(std::initializer_list<TokenType> types) {
    for (auto type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }
    return false;
}

bool Parser::check(TokenType type) {
    if (isAtEnd())
        return false;
    return peek().type == type;
}

Token Parser::advance() {
    if (!isAtEnd())
        ++current;
    return previous();
}

bool Parser::isAtEnd() { return current >= tokens.size(); }

Token Parser::peek() { return tokens.at(current); }

Token Parser::previous() { return tokens.at(current - 1); }
