#include "relevance.hpp"
#include <string>
int relev(const Document& doc, std::string text){
    std::vector<std::string> tok = tokenize(text);
    int s = 0;
    std::vector<std::string> d = tokenize(doc.content);
    for (std::size_t i = 0; i < tok.size(); ++i){
        for (std::size_t j = 0; j < d.size(); ++j){
            if (d[j] == tok[i]){
                s += 1;
            }
        }
    }
    return s;
}