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

    std::vector<Point> swipePath;

    std::ifstream swipeFile("backend/swipes.csv");
    if (!swipeFile.is_open()) {
        std::cout << "error opening file\n";
        return 1;
    }

    std::string x;
    std::string y;
    std::getline(swipeFile, x);
    while (std::getline(swipeFile, x, ',') && std::getline(swipeFile, y)) {
        swipePath.push_back(Point{std::stod(x), std::stod(y)});
    }
    if (swipePath.empty()) {
        std::cerr << "No swipe points found in backend/swipes.csv\n";
        return 1;
    }

    std::string closestWord = paths[0].word;
    double closestWordScore = comparePath(swipePath, paths[0].path);

    for (const auto &word : paths) {
        auto currentScore = (comparePath(swipePath, word.path));
        if (currentScore < closestWordScore) {
            closestWord = word.word;
            closestWordScore = currentScore;
        }
    }

    // should be cat
    std::cout << "predicted word: " << closestWord << '\n';
    return 0;
}
