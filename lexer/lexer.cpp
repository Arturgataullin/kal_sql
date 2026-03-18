#include "lexer/lexer.h"

#include <cctype>
#include <unordered_map>
#include <utility>

namespace {
     const std::unordered_map<std::string, TokenType> kKeywords = {
        {"create", TokenType::Create},
        {"table", TokenType::Table},
        {"insert", TokenType::Insert},
        {"values", TokenType::Values},
        {"select", TokenType::Select},
        {"from", TokenType::From},
        {"where", TokenType::Where},

        {"int", TokenType::IntType},
        {"string", TokenType::StrType},

        {"and", TokenType::And},
        {"or", TokenType::Or},
    };
}

Lexer::Lexer(std::string str) : input_(std::move(str)) {}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (!is_at_end()) {
        skip_whitespace();
        if (is_at_end()) {
            break;
        }
        tokens.push_back(scan_token());
    }
    tokens.push_back(Token{TokenType::EndOfFile, "", pos_});
    return tokens;
}

void Lexer::skip_whitespace() {
    while (!is_at_end()) {
        char c = peek();

        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            advance();
            continue;
        }

        break;
    }
}

bool Lexer::is_at_end() const {
    return pos_ >= input_.size();
}

char Lexer::peek() const {
    if (is_at_end()) return '\0';
    return input_[pos_];
}

char Lexer::peek_next() const {
    if (pos_ + 1 >= input_.size()) {
        return '\0';
    }
    return input_[pos_ + 1];
}

char Lexer::advance() {
    return input_[pos_++];
}

bool Lexer::match(char expected) {
    if (is_at_end() || input_[pos_] != expected) {
        return false;
    }
    ++pos_;
    return true;
}

Token Lexer::scan_token() {
    const std::size_t start = pos_;
    const char c = advance();

    if (is_alpha(c) || c == '_') {
        --pos_;
        return scan_identifier_or_keyword();
    }

    if (is_digit(c)) {
        --pos_;
        return scan_number();
    }

    switch (c) {
        case '(':
            return make_token(TokenType::LParen, start, 1);
        case ')':
            return make_token(TokenType::RParen, start, 1);
        case ',':
            return make_token(TokenType::Comma, start, 1);
        case ';':
            return make_token(TokenType::Semicolon, start, 1);
        case '*':
            return make_token(TokenType::Star, start, 1);
        case '=':
            return make_token(TokenType::Equal, start, 1);

        case '!':
            if (match('=')) {
                return make_token(TokenType::NotEqual, start, 2);
            }
            error("unexpected character '!'. Did you mean '!='?");
        case '<':
            if (match('=')) {
                return make_token(TokenType::LessEqual, start, 2);
            }
            return make_token(TokenType::Less, start, 1);

        case '>':
            if (match('=')) {
                return make_token(TokenType::GreaterEqual, start, 2);
            }
            return make_token(TokenType::Greater, start, 1);

        case '"':
            --pos_;
            return scan_string();

        default:
            error(std::string("unexpected character: '") + c + "'");
    }
}

Token Lexer::scan_identifier_or_keyword() {
    const std::size_t start = pos_;

    while (!is_at_end() && is_alnum_or_underscore(peek())) {
        advance();
    }

    std::string lexeme = input_.substr(start, pos_ - start);
    std::string lower = to_lower(lexeme);

    auto it = kKeywords.find(lower);
    if (it != kKeywords.end()) {
        return Token{it->second, lexeme, start};
    }

    return Token{TokenType::Identifier, lexeme, start};
}

Token Lexer::scan_number() {
    const std::size_t start = pos_;

    while (!is_at_end() && is_digit(peek())) {
        advance();
    }

    return Token{TokenType::Integer, input_.substr(start, pos_ - start), start};
}

Token Lexer::scan_string() {
    const std::size_t start = pos_;

    // opening quote
    if (advance() != '"') {
        error("internal lexer error while scanning string");
    }

    std::string value;

    while (!is_at_end()) {
        char c = advance();

        if (c == '"') {
            return Token{TokenType::String, value, start};
        }

        // simple escape support
        if (c == '\\') {
            if (is_at_end()) {
                error("unfinished escape sequence in string");
            }

            char escaped = advance();
            switch (escaped) {
                case '"':  value.push_back('"');  break;
                case '\\': value.push_back('\\'); break;
                case 'n':  value.push_back('\n'); break;
                case 't':  value.push_back('\t'); break;
                default:
                    error(std::string("unsupported escape sequence: \\") + escaped);
            }
            continue;
        }

        value.push_back(c);
    }

    error("unterminated string literal");
}

Token Lexer::make_token(TokenType type, std::size_t start, std::size_t length) const {
    return Token{type, input_.substr(start, length), start};
}

void Lexer::error(const std::string& message) const {
    throw std::runtime_error(
        "Lexer error at position " + std::to_string(pos_) + ": " + message
    );
}

bool Lexer::is_alpha(char c) {
    return std::isalpha(static_cast<unsigned char>(c)) != 0;
}

bool Lexer::is_digit(char c) {
    return std::isdigit(static_cast<unsigned char>(c)) != 0;
}

bool Lexer::is_alnum_or_underscore(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_';
}

std::string Lexer::to_lower(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}