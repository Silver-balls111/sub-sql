#pragma once
#include "globals.hpp"
#include <initializer_list>
#include <vector>

class Parser {
  public:
    Parser(std::vector<Token> tokens) : m_tokens(tokens) {}
    Token advance();

    std::string tableName();
    std::string columnName();

    bool match(std::initializer_list<TokenType> types, const std::string &msg);
    bool match(std::initializer_list<TokenType> types);
    bool isAtEnd();
    bool check(TokenType type);
    Token peek();
    Token previous();

  private:
    std::vector<Token> m_tokens;
    int m_current{0};
};

parser_result_t parse(std::vector<Token> &tokens);
