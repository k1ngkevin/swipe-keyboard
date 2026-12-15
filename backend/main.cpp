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

    const std::vector<Point> testPath{
        {0.0, 0.0}, {2.0, 0.0}, {6.0, 0.0}, {6.0, 1.0}, {6.0, 4.0},
    };
    std::vector<Point> newPath = resample(testPath, 5);

    for (const auto &point : newPath) {
        std::cout << point << '\n';
    }
    return 0;
}