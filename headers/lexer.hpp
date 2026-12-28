#pragma once

#include "token.hpp"
#include <string>
#include <unordered_map>
#include <vector>

class Scanner {
  public:
    Scanner(const std::string& source) : source(source) {}
    std::vector<Token> scanTokens();

  private:
    bool isNum(char c);
    bool isAtEnd();
    void scanToken();
    char advance();
    void addToken(TokenType type, bool nocase);
    char peek();
    bool match(char expected);
    void identifier();
    void number();
    void text();

    const std::string& source;
    std::vector<Token> tokens;
    static std::unordered_map<std::string, TokenType> keywords;
    int start{0};
    int current{0};
};

std::vector<Token> lex(const std::string &source);
