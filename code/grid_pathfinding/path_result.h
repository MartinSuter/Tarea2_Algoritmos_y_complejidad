#pragma once
#include <string>

struct PathResult {
    bool found;
    long long score;
    std::string path;
    int remaining_lives;
};