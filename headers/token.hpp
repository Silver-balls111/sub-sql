#pragma once

#include <string>

enum TokenType{
    // Single-character tokens
    LEFT_PARAN, RIGHT_PARAN, STAR, SEMICOLON,
    COMMA,

    // data types
    INT, REAL, TEXT, BLOB, EMPTY, //(no null in enum so)

    // Literals
    IDENTIFIER,

    // Keywords
    SELECT, COUNT, FROM, 
    CREATE, TABLE,
};

struct Token {
    TokenType type;
    std::string lexeme;
    Token(TokenType type, std::string lexeme)
    : type(type), lexeme(lexeme) {}
};
