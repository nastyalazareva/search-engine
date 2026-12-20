#pragma once
#include <vector>
#include <filesystem>
#include <string>
struct Parse{
    std::vector<std::string> commands;
    std::vector<std::filesystem::path> files;
    std::string line;
    int top = -1;
    Parse(int argc, char* argv[]);
};