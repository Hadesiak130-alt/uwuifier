#include "../include/tokenizer.hpp"
#include <sodium/randombytes.h>
#include <string>
#include <sodium.h>
#include <iostream>
#include <fstream>

std::string endings[] = {"UwU", "OwO", "x3", ">:3", ":3", ">w<", "^w^", "rawr~", "nya~", "nyaa~", "nuzzles", "nuzzles you", "nuzzles uwu", "nuzzles owo", "nuzzles x3", "nuzzles >w<", "nuzzles ^w^", "nuzzles rawr~", "nuzzles nya~", "nuzzles nyaa~"};

int main(int argc, char *argv[]) {
    bool fileMode = false;
    if (sodium_init() < 0) return 1;
    std::string source;
    if (argc > 1 && std::string(argv[1]) == "-s") {
        source = argv[2];
    } else if (argc > 1 && std::string(argv[1]) == "-f") {
        std::ifstream file(argv[2]);
        source = std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        fileMode = true;
    }
    Tokenizer token(source);
    token.tokenize();
    for (const auto& t : token.tokens) {
        //std::cout << "Token: " << token.get(t) << " Type: " << static_cast<int>(t.type) << std::endl;
        if (t.type == TokenType::Word) {
            if (randombytes_uniform(2) == 0) {
                for (size_t i = t.start; i < t.end; ++i) {
                    if (source[i] == 'l' || source[i] == 'r') {
                        source[i] = 'w';
                    } else if (source[i] == 'L' || source[i] == 'R') {
                        source[i] = 'W';
                    }
                }
            }
        }
    }
    if (randombytes_uniform(2)) {
        source.append(" " + endings[randombytes_uniform(sizeof(endings) / sizeof(endings[0]))]);
    }
    if (fileMode) {
        std::ofstream file(argv[2]);
        file << source;
    } else {
        std::cout << source << std::endl;
    }
    return 0;
}