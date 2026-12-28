#include "../headers/lexer.hpp"
#include "../headers/error.hpp"
#include "../headers/token.hpp"
#include <format>

std::unordered_map<std::string, TokenType> Scanner::keywords = {
    {"int", INT_T},     {"integer", INT_T}, // to pass test
    {"real", REAL_T},   {"text", TEXT_T},   {"blob", BLOB_T}, {"null", EMPTY_T},

    {"and", AND},       {"or", OR},

    {"select", SELECT}, {"count", COUNT},   {"from", FROM},   {"where", WHERE},

    {"create", CREATE}, {"table", TABLE},
};

std::vector<Token> lex(const std::string &source) {
    Scanner s(source);
    return s.scanTokens();
}

bool Scanner::isNum(char c) { return c >= 48 && c <= 57; }

bool Scanner::isAtEnd() { return current >= source.length(); }

char Scanner::advance() { return source.at(current++); }

void Scanner::addToken(TokenType type, bool nocase = false) {
    auto lexeme = source.substr(start, current - start);
    if (nocase)
        std::transform(lexeme.begin(), lexeme.end(), lexeme.begin(),
                       [](unsigned char c) { return std::tolower(c); });
    tokens.push_back(Token(type, lexeme));
}

char Scanner::peek() {
    if (isAtEnd())
        return '\0';
    return source.at(current);
}

bool Scanner::match(char expected) {
    if (isAtEnd())
        return false;
    if (peek() != expected)
        return false;
    advance();
    return true;
}

void Scanner::identifier() {
    while (std::isalnum(peek()) || peek() == '_')
        advance();
    auto text = source.substr(start, current - start);
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    if (keywords.contains(text)) {
        TokenType type = keywords[text];
        addToken(type);
    } else {
        addToken(IDENTIFIER, true);
    }
}

void Scanner::number() {
    bool is_real{false};
    while (isNum(peek()))
        advance();
    if (peek() == '.') {
        is_real = true;
        advance();
    }
    while (isNum(peek()))
        advance();
    is_real ? addToken(REAL) : addToken(INT);
}

void Scanner::text() {
    while (peek() != '\'')
        advance();
    if (isAtEnd()) {
        Error::lexError(start, "Expected closing apostrophe (').");
        return;
    }
    // remove '', since current is already at ' we consume it later
    ++start;
    addToken(TEXT);
    advance();
}

std::vector<Token> Scanner::scanTokens() {
    while (!isAtEnd()) {
        // start of the next token
        start = current;
        scanToken();
    }
    return tokens;
}

void Scanner::scanToken() {
    char c = advance();
    // clang-format off
    switch (c) {
    case '(': addToken(LEFT_PARAN);     break;
    case ')': addToken(RIGHT_PARAN);    break;
    case '*': addToken(STAR);           break;
    case ';': addToken(SEMICOLON);      break;
    case ',': addToken(COMMA);          break;
    case '=': addToken(EQUAL);          break;
    case '\'': text();                  break;
    case '!': { 
        match('=') ? addToken(NOT_EQUAL) : addToken(NOT);
        break;
    }
    case '>': { 
        match('=') ? addToken(GREATER_EQUAL) : addToken(GREATER);
        break;
    }
    case '<': { 
        match('=') ? addToken(LESS_EQUAL) : addToken(LESS);
        break;
    }
    case ' ':
    case '\r':
    case '\t':
    case '\n':
        break;
    // clang-format on
    default: {
        if (isNum(c)) {
            number();
            break;
        }
        if (std::isalpha(c) || c == '_') {
            identifier();
            break;
        }
        auto msg = std::format("Unexpected character '{}'", c);
        Error::lexError(current - 1, msg);
        break;
    }
    }
}
