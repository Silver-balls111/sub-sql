#include "../headers/token.hpp"
#include "../headers/lexer.hpp"
#include "../headers/error.hpp"
#include <format>

std::unordered_map<std::string, TokenType> Scanner::keywords = {
    {"int", INT},
    {"integer", INT}, // to pass test
    {"real", REAL},
    {"text", TEXT},
    {"blob", BLOB},
    {"null", EMPTY},

    {"select", SELECT},
    {"count", COUNT},
    {"from", FROM},

    {"create", CREATE},
    {"table", TABLE},
};

std::vector<Token> lex(const std::string &source){
    Scanner s(source);
    return s.scanTokens();
}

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
    case ' ':
    case '\r':
    case '\t':
    case '\n':
        break;
    // clang-format on
    default: {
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
