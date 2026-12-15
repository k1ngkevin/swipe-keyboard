#pragma once
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

struct Point {
    double x;
    double y;
};

struct WordTemplate {
    std::string word;
    std::vector<Point> path;
};

using Keyboard = std::unordered_map<char, Point>;

std::ostream &operator<<(std::ostream &out, const Point &point);
Keyboard createKeyboard(const std::filesystem::path &path);
std::vector<Point> makeWordPath(std::string word, Keyboard &keyboard);
std::vector<WordTemplate> generatePaths(std::vector<std::string> &words,
                                        Keyboard &keyboard);