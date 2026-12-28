#pragma once

#include <string>

enum TokenType{
    // Single-character tokens
    LEFT_PARAN, RIGHT_PARAN, STAR, SEMICOLON, COMMA,

    // Relational operators
    EQUAL, NOT, NOT_EQUAL, GREATER, GREATER_EQUAL, LESS, LESS_EQUAL,

    AND, OR,

    // data types
    INT_T, REAL_T, TEXT_T, BLOB_T, EMPTY_T, //(no null in enum so)

    // data
    INT, REAL, TEXT, BLOB,

    // Literals
    IDENTIFIER,

    // Keywords
    SELECT, COUNT, FROM, WHERE,
    CREATE, TABLE,
};

struct Token {
    TokenType type;
    std::string lexeme;
    Token(TokenType type, std::string lexeme)
    : type(type), lexeme(lexeme) {}
};
