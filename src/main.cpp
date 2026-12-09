#include "../include/tokenizer.hpp"
#include <sodium/randombytes.h>
#include <string>
#include <sodium.h>
#include <iostream>
#include <fstream>

std::string endings[0] = {};

std::string words;

std::ifstream file("./words/endings.txt");

int main(int argc, char *argv[]) {

    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            endings[sizeof(endings) / sizeof(endings[0])] = line;
        }
        file.close();
    } else {
        std::cerr << "Unable to open endings.txt" << std::endl;
    }
    bool fileMode = false;
    int oneinn = 2;
    if (sodium_init() < 0) return 1;
    std::string source;
    if (argc > 1 && std::string(argv[1]) == "-s") {
        source = argv[2];
    } else if (argc > 1 && std::string(argv[1]) == "-f") {
        std::ifstream file(argv[2]);
        source = std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        fileMode = true;
    }
    if (argc > 3 && std::string(argv[3]) == "-n") {
        oneinn = std::stoi(argv[4]);
    }
    Tokenizer token(source);
    std::string output;

    for (const auto& t : token.tokens) {
        std::string part = source.substr(t.start, t.end - t.start);

        if (t.type == TokenType::Word) {
            if (randombytes_uniform(oneinn) == 0) {
                for (char& c : part) {
                    if (c == 'l' || c == 'r') c = 'w';
                    else if (c == 'L' || c == 'R') c = 'W';
                }
            }
        }

        output += part;

        if (t.type == TokenType::Punctuation) {
            if (randombytes_uniform(oneinn) == 0) {
                output += " " + endings[randombytes_uniform(
                    sizeof(endings) / sizeof(endings[0])
                )];
                output += " ";
            }
        }
    }

    if (randombytes_uniform(oneinn) == 0) {
        output += " " + endings[randombytes_uniform(
            sizeof(endings) / sizeof(endings[0])
        )];
    }
    if (fileMode) {
            std::ofstream file(argv[2]);
            file << output;
        } else {
            std::cout << output << std::endl;
    }
    return 0;
}