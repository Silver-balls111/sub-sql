#pragma once
#include "../headers/ast.hpp"
#include "../headers/token.hpp"
#include <expected>
#include <initializer_list>
#include <variant>
#include <vector>

class Parser {
  public:
    Parser(std::vector<Token> tokens) : tokens(tokens) {}
    std::expected<std::variant<SelectStmt>, int> parse();

  private:
    std::variant<SelectStmt> statement();
    SelectStmt Select();
    std::vector<std::string> columnList();
    std::string column();
    std::string table();

    bool match(std::initializer_list<TokenType> types);
    bool isAtEnd();
    bool check(TokenType type);
    Token advance();
    Token peek();
    Token previous();

    std::vector<Token> tokens;
    int current{0};
};


