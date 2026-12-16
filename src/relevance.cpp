#include "relevance.hpp"
#include <string>
#include <set>
int relev(const Document& doc, std::string text){
    std::vector<std::string> tok1 = tokenize(text);
    int s = 0;
    std::vector<std::string> d = tokenize(doc.content);
    std::set<std::string> tok(tok1.begin(), tok1.end());
    for (const std::string& i: d){
        for (const std::string& j: tok){
            if (i == j){
                s += 1;
            }
        }
    }
    return s;
}