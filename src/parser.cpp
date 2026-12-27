#include "../headers/parser.hpp"
#include "../headers/CREATE.hpp"
#include "../headers/SELECT.hpp"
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
