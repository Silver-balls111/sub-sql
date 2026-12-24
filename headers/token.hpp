#pragma once

#include <string>

enum TokenType{
    // Single-character tokens
    LEFT_PARAN, RIGHT_PARAN, STAR, SEMICOLON,
    COMMA,

    // Literals
    IDENTIFIER,

    // Keywords
    SELECT, COUNT, FROM, 
};

struct Token {
    TokenType type;
    std::string lexeme;
    Token(TokenType type, std::string lexeme)
    : type(type), lexeme(lexeme) {}
};
