
#pragma once

#include <string>
#include <string_view>
#include <vector>

enum class TokenType {
    Word,
    Whitespace,
    Punctuation,
    Unknown
};

struct Token {
    TokenType type;
    size_t start;
    size_t end;
};

struct Tokenizer {
    std::string source;
    std::vector<Token> tokens;

    Tokenizer(std::string text);

    static Tokenizer fromFile(const std::string& path);

    void tokenize();

    std::string_view get(const Token& token) const;

    std::string reconstruct() const;
};