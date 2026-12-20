#include "parseline.hpp"
#include <stdexcept>
Parse::Parse(int argc, char* argv[]){
    for (int i = 0; i < argc; ++i){
        commands.push_back(argv[i]);
    }
    int i = 1;
    while (i < argc){
        if (commands[i] == "--docs"){
            ++i;
            while (i < argc && commands[i].substr(0, 2) != "--"){
                files.push_back(argv[i]);
                ++i;
            }
        }
        else if (commands[i] == "--query"){
            if (i + 1 >= argc){
                throw std::runtime_error("No text for query");
            }
            line = commands[i+1];
            i += 2;
        }
        else if (commands[i] == "--top"){
            if (i + 1 >= argc){
                throw std::runtime_error("No value for top");
            }
            try {
                top = std::stoi(commands[i+1]);
                i += 2;
            }
            catch (...){
                throw std::runtime_error("Invalid argument for --top");
            }
            if (top <= 0){
                throw std::runtime_error("Top must be >0");
            }
        }
        else {
            throw std::runtime_error("Unknown argument " + commands[i]);
        }
    }
    if (files.size() == 0){
        throw std::runtime_error("No files");
    }
    if (line.size() == 0){
        throw std::runtime_error("No text for searching");
    }
}