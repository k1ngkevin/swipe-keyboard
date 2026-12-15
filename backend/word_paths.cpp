#include "word_paths.hpp"
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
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

std::vector<Point> resample(const std::vector<Point> &path, int count) {
    if (path.empty() || count <= 0) {
        return {};
    }
    if (count == 1) {
        return {path.front()};
    }

    const auto sampleCount = static_cast<std::size_t>(count);
    double totalDistance{0};

    for (std::size_t i{1}; i < path.size(); i++) {
        totalDistance += path[i - 1].distanceTo(path[i]);
    }
    if (totalDistance == 0.0) {
        return std::vector<Point>(sampleCount, path.front());
    }

    double spacing = totalDistance / (count - 1);
    double distanceToNextPoint2{spacing};

    std::vector<Point> newPath;
    newPath.reserve(sampleCount);
    newPath.push_back(path.front());

    for (std::size_t i{1}; i < path.size() && newPath.size() < sampleCount - 1;
         i++) {
        Point start = path[i - 1];
        const Point &end = path[i];
        double distanceToNextPoint1 = start.distanceTo(end);
        if (distanceToNextPoint1 == 0.0) {
            continue;
        }

        while (newPath.size() < sampleCount - 1 &&
               distanceToNextPoint2 <= distanceToNextPoint1) {
            double t = distanceToNextPoint2 / distanceToNextPoint1;
            double x = start.x + t * (end.x - start.x);
            double y = start.y + t * (end.y - start.y);
            newPath.push_back(Point{x, y});

            start = newPath.back();
            distanceToNextPoint1 -= distanceToNextPoint2;
            distanceToNextPoint2 = spacing;
        }

        distanceToNextPoint2 -= distanceToNextPoint1;
    }

    newPath.resize(sampleCount, path.back());
    return newPath;
}

double comparePath(const std::vector<Point> &path1,
                   const std::vector<Point> &path2, int count) {
    auto newPath1 = resample(path1, count);
    auto newPath2 = resample(path2, count);
    if (newPath1.empty() || newPath2.empty()) {
        return std::numeric_limits<double>::infinity();
    }
    double totalDistance{0};

    for (int i{0}; i < count; i++) {
        totalDistance += newPath1[i].distanceTo(newPath2[i]);
    }

    return totalDistance / count;
}
