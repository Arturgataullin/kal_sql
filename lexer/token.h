#pragma once
#include <string>


enum class TokenType {
    EndOfFile,

    Identifier,
    Integer,
    String,

    // keywords
    Select,
    Create,
    Insert,
    Table, 
    From,
    Where,
    Values,

    IntType,
    StrType,

    // punctuation
    LParen,      // (
    RParen,      // )
    Comma,       // ,
    Semicolon,   // ;
    Star,        // *

    // operators
    Equal,       // =
    NotEqual,    // !=
    Less,        // <
    LessEqual,   // <=
    Greater,     // >
    GreaterEqual, // >=

    And,
    Or
};

struct Token {
    TokenType type;
    std::string lexeme;
    std::size_t position = 0;
};

inline std::string_view to_string(TokenType type) {
    switch (type) {
        case TokenType::EndOfFile:    return "EndOfFile";
        case TokenType::Identifier:   return "Identifier";
        case TokenType::Integer:      return "Integer";
        case TokenType::String:       return "String";

        case TokenType::Create:       return "Create";
        case TokenType::Table:        return "Table";
        case TokenType::Insert:       return "Insert";
        case TokenType::Values:       return "Values";
        case TokenType::Select:       return "Select";
        case TokenType::From:         return "From";
        case TokenType::Where:        return "Where";

        case TokenType::IntType:      return "IntType";
        case TokenType::StrType:   return "StringType";

        case TokenType::And:          return "And";
        case TokenType::Or:           return "Or";

        case TokenType::LParen:       return "LParen";
        case TokenType::RParen:       return "RParen";
        case TokenType::Comma:        return "Comma";
        case TokenType::Semicolon:    return "Semicolon";
        case TokenType::Star:         return "Star";

        case TokenType::Equal:        return "Equal";
        case TokenType::NotEqual:     return "NotEqual";
        case TokenType::Less:         return "Less";
        case TokenType::LessEqual:    return "LessEqual";
        case TokenType::Greater:      return "Greater";
        case TokenType::GreaterEqual: return "GreaterEqual";
    }
    return "Unknown";
}

