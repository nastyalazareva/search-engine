#include "relevance.hpp"
#include <string>
#include <set>
#include <unordered_map>
#include <algorithm>
Out relev(const Document& doc, std::string text){
    Out out;
    std::vector<std::string> tok;
    for (const std::string& w: tokenize(text)){
        if (std::find(tok.begin(), tok.end(), w) == tok.end()){
            tok.push_back(w);
        }
    }
    std::vector<std::string> d = tokenize(doc.content);
    out.all_tok = d.size();
    std::unordered_map<std::string, int> sl;
    for (const std::string& i: d){
        for (const std::string& j: tok){
            if (i == j){
                sl[i] += 1;
            }
        }
    }
    for (const std::string& s: tok){
        out.words.push_back(make_pair(s, sl[s]));
    }
    return out;
}