#pragma once
#include "../headers/ast.hpp"
#include "../headers/token.hpp"
#include <expected>
#include <initializer_list>
#include <variant>
#include <vector>

class Parser {
  public:
    Parser(std::vector<Token> tokens) : m_tokens(tokens) {}
    Token advance();

    std::string table();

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

auto parse(std::vector<Token> &tokens)
    -> std::expected<std::variant<SelectStmt, CreateStmt>, int>;

class SelectParser {
  public:
    SelectParser(Parser &p) : p(p) {}
    SelectStmt select();

  private:
    std::vector<std::string> columnList();
    std::string column();

    Parser &p;
};

class CreateParser {
  public:
    CreateParser(Parser &p) : p(p) {}
    CreateStmt create();

  private:
    std::string columnName();
    TokenType columnType();

    Parser &p;
};
