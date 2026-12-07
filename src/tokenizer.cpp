
#include "../include/tokenizer.hpp"

#include <fstream>
#include <iterator>
#include <cctype>
#include <utility>

Tokenizer::Tokenizer(std::string text)
    : source(std::move(text)) {
    tokenize();
}

Tokenizer Tokenizer::fromFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);

    return Tokenizer({
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    });
}

void Tokenizer::tokenize() {
    tokens.clear();

    size_t i = 0;

    while (i < source.size()) {
        size_t start = i;
        unsigned char c = source[i];

        TokenType type;

        if (std::isspace(c)) {
            type = TokenType::Whitespace;

            while (i < source.size() &&
                   std::isspace((unsigned char)source[i]))
                ++i;
        }
        else if (std::isalnum(c) || c == '_') {
            type = TokenType::Word;

            while (i < source.size() &&
                   (std::isalnum((unsigned char)source[i]) ||
                    source[i] == '_'))
                ++i;
        }
        else if (std::ispunct(c)) {
            type = TokenType::Punctuation;
            ++i;
        }
        else {
            type = TokenType::Unknown;
            ++i;
        }

        tokens.push_back({type, start, i});
    }
}

std::string_view Tokenizer::get(const Token& token) const {
    return std::string_view(source).substr(
        token.start, token.end - token.start
    );
}

std::string Tokenizer::reconstruct() const {
    return source;
}