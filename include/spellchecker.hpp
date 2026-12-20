#pragma once
#include "document.hpp"
#include <vector>
#include <unordered_map>
#include <string>
class Check{
    std::unordered_map<std::string, std::size_t> dict;
    public:
        Check(const std::vector<Document>& sp);
        std::string check_word(const std::string& s) const;
};