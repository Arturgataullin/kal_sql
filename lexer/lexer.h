#pragma once

#include "lexer/token.h"
#include <string>
#include <vector>
#include <stdexcept>

class Lexer {
public:
    explicit Lexer(std::string input);

    std::vector<Token> tokenize();

private:
    std::string input_;
    std::size_t pos_ = 0;

private:
    bool is_at_end() const;
    char peek() const;
    char peek_next() const;
    char advance();
    bool match(char expected);

    void skip_whitespace();

    Token scan_token();
    Token scan_identifier_or_keyword();
    Token scan_number();
    Token scan_string();

    Token make_token(TokenType type, std::size_t start,  std::size_t length) const;
    void error(const std::string& message) const;

    static bool is_alpha(char c);
    static bool is_digit(char c);
    static bool is_alnum_or_underscore(char c);
    static std::string to_lower(std::string s);
};