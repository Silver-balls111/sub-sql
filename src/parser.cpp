#include "../headers/parser.hpp"
#include "../headers/error.hpp"
#include <exception>

auto parse(std::vector<Token> &tokens)
    -> std::expected<std::variant<SelectStmt, CreateStmt>, int> {
    try {
        Parser p(tokens);
        Token t = p.advance();
        switch (t.type) {
        case SELECT: {
            SelectParser sp(p);
            return sp.select();
        }
        case CREATE: {
            CreateParser cp(p);
            return cp.create();
        }
        default: {
            Error::parserError("Unexpected keyword " + t.lexeme + " at start.");
            throw std::exception();
        }
        }
    } catch (...) {
        return std::unexpected(1);
    }
}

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

std::string Parser::table() {
    match({IDENTIFIER}, "Expected table name got " + peek().lexeme + " after " +
                            previous().lexeme);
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

bool Parser::match(std::initializer_list<TokenType> types,
                   const std::string &msg) {
    if (match(types))
        return true;
    Error::parserError(msg);
    throw std::exception();
}

bool Parser::check(TokenType type) {
    if (isAtEnd())
        return false;
    return peek().type == type;
}

Token Parser::advance() {
    if (!isAtEnd())
        ++m_current;
    return previous();
}

bool Parser::isAtEnd() { return m_current >= m_tokens.size(); }

Token Parser::peek() { return m_tokens.at(m_current); }

Token Parser::previous() { return m_tokens.at(m_current - 1); }
