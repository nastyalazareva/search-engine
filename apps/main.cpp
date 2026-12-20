#include "document.hpp"
#include "tokenizer.hpp"
#include <iostream>
#include "relevance.hpp"
#include <algorithm>
#include "parseline.hpp"
#include <cmath>

int main(int argc, char* argv[]) {
    try{
        Parse p(argc, argv);
        std::vector<std::pair<Document, Out>> docs;
        for (std::size_t i = 0; i < p.files.size(); ++i){
            std::unique_ptr<DocumentReader> reader = makeReader(p.files[i]);
            for (const auto& d: reader->read(p.files[i])){
                docs.push_back(std::make_pair(d, relev(d, p.line)));
            }
        }
        std::stable_sort(docs.begin(), docs.end(), [](const std::pair<Document, Out>& d1, const std::pair<Document, Out>& d2){return d1.second.sum() > d2.second.sum();});
        int true_top = p.top;
        if(true_top == -1 || true_top > static_cast<int>(docs.size())){
            true_top = static_cast<int>(docs.size());
        }
        std::cout << std::fixed << std::setprecision(2);
        for (int i = 0; i < true_top; ++i){
            if(docs[i].second.sum() == 0){
                break;
            }
            const Document& file = docs[i].first;
            const Out& out = docs[i].second;
            std::cout << i + 1 << ". " << file.path.filename().string() << " - " << '"' << file.name << '"' << std::endl;
            for (std::size_t j = 0; j < out.words.size(); ++j){
                if (j != 0){
                    std::cout << ", ";
                }
                std::cout << out.words[j].first << ": " <<out.words[j].second;
            }
            std::cout << std::endl;
            std::cout << "total: " << out.sum() << " of " << out.all_tok << " tokens (" << 100 * static_cast<double>(out.sum()) / out.all_tok << "%)" << std::endl;
        }
    }
    catch(const std::exception& e){
        std::cerr << "error: " << e.what() << std::endl;
        return 1;
    }
}