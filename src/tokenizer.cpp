#include "tokenizer.hpp"
#include <cctype>
std::vector<std::string> tokenize(const std::string& text){
    std::vector<std::string> ans;
    std::string a = "";
    for (std::size_t i = 0; i < text.size(); ++i){
        if (std::isalpha(text[i]) || std::isdigit(text[i])){
            a += std::tolower(text[i]);
        }
        else if (text[i] != '\''){
            if(!a.empty()){
                ans.push_back(a);
            }
            a = "";
        }
    }
    if(!a.empty()){
        ans.push_back(a);
    }
    return ans;
}