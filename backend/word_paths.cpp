#include "word_paths.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

std::ostream &operator<<(std::ostream &out, const Point &point) {
    return out << '(' << point.x << ", " << point.y << ')';
}

Keyboard createKeyboard(const std::filesystem::path &path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cout << "error opening file\n";
        return Keyboard{};
    }

    Keyboard keyboard{};
    std::string key, x, y;
    std::getline(file, key);
    while (std::getline(file, key, ',') && std::getline(file, x, ',') &&
           std::getline(file, y)) {

        keyboard[key[0]] = Point{std::stod(x), std::stod(y)};
    }

    return keyboard;
}

std::vector<Point> makeWordPath(std::string word, Keyboard &keyboard) {
    std::vector<Point> wordPath;
    for (const auto &c : word) {
        wordPath.push_back(Point{keyboard[c].x, keyboard[c].y});
    }

    return wordPath;
}

std::vector<WordTemplate> generatePaths(std::vector<std::string> &words,
                                        Keyboard &keyboard) {
    std::vector<WordTemplate> wordPaths;
    wordPaths.reserve(words.size());

    for (const auto &word : words) {
        wordPaths.push_back(WordTemplate{word, makeWordPath(word, keyboard)});
    }

    return wordPaths;
}