#include "word_paths.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>

int main() {
    std::ifstream file("backend/words.txt");
    if (!file.is_open()) {
        std::cout << "error opening file\n";
        return 1;
    }

    std::vector<std::string> words{};
    std::string s;
    while (std::getline(file, s)) {
        words.push_back(s);
    }

    Keyboard keyboard = createKeyboard("backend/keyboard.csv");
    std::vector<WordTemplate> paths = generatePaths(words, keyboard);

    std::cout << paths[0].word << '\n';
    for (const auto &point : paths[0].path) {
        std::cout << point << '\n';
    }
    return 0;
}