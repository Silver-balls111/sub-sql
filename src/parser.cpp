#include "../headers/parser.hpp"
#include "../headers/error.hpp"
#include <exception>

auto parse(std::vector<Token> &tokens)
    -> std::expected<std::variant<SelectStmt>, int> {
    try {
        Parser p(tokens);
        Token t = p.advance();
        switch (t.type) {
        case SELECT: {
            SelectParser sp(p);
            return sp.select();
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
    if (!p.match({FROM})) {
        Error::parserError("Expected 'FROM' got " + p.peek().lexeme);
        throw std::exception();
    }
    s.table_name = p.table();
    while (p.match({SEMICOLON})) {
    }
    return s;
}

std::string SelectParser::column() {
    if (!p.match({IDENTIFIER, STAR})) {
        Error::parserError("Expected column name got " + p.peek().lexeme +
                           " after " + p.previous().lexeme);
        throw std::exception();
    }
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

std::string Parser::table() {
    if (!match({IDENTIFIER})) {
        Error::parserError("Expected table name got " + peek().lexeme +
                           "after " + previous().lexeme);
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
        ++m_current;
    return previous();
}

bool Parser::isAtEnd() { return m_current >= m_tokens.size(); }

Token Parser::peek() { return m_tokens.at(m_current); }

Token Parser::previous() { return m_tokens.at(m_current - 1); }
