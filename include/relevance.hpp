#pragma once
#include <string>
#include "document.hpp"
#include "tokenizer.hpp"
struct Out{
    std::vector<std::pair<std::string, int>> words;
    int all_tok = 0;
    int sum() const{
        int s = 0;
        for (const auto& p: words){
            s += p.second;
        }
        return s;
    }
};
Out relev(const Document& doc, const std::vector<std::string>& text);
