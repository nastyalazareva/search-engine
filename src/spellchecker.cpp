#include "spellchecker.hpp"
#include "tokenizer.hpp"
#include <rapidfuzz/distance/Levenshtein.hpp>
Check::Check(const std::vector<Document>& sp){
    for (const auto& s: sp){
        for (const auto& w: tokenize(s.content)){
            dict[w] += 1;
        }
    }
}
std::string Check::check_word(const std::string& s) const{
    if (dict.find(s) != dict.end()){
        return s;
    }
    std::size_t mi_r = 3;
    std::size_t ma_fr = 0;
    std::string best;
    for (const auto& [key, value]: dict){
        std::size_t r = rapidfuzz::levenshtein_distance(s, key, {1, 1, 1}, 2);
        if (r < mi_r && r <= 2){
            best = key;
            mi_r = r;
            ma_fr = value;
        }
        else if (r == mi_r && value > ma_fr && r <= 2){
            ma_fr = value;
            best = key;
        }
    }
    return best;
}