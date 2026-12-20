#include "document.hpp"
#include "tokenizer.hpp"
#include <iostream>
#include "relevance.hpp"
#include <algorithm>
#include "parseline.hpp"
#include "spellchecker.hpp"
#include <iomanip>

int main(int argc, char* argv[]) {
    try{
        Parse p(argc, argv);
        std::vector<Document> all_docs;
        for (std::size_t i = 0; i < p.files.size(); ++i){
            std::unique_ptr<DocumentReader> reader = makeReader(p.files[i]);
            for (const auto& d: reader->read(p.files[i])){
                all_docs.push_back(d);
            }
        }
        Check checker(all_docs);
        std::vector<std::string> fixed_line;
        std::vector<std::string> corrected;
        std::vector<std::string> deleted;
        for (const std::string& s: tokenize(p.line)){
            std::string fixed_s = checker.check_word(s);
            if (fixed_s != ""){
                if (fixed_s != s && std::find(corrected.begin(), corrected.end(), s) == corrected.end()){
                    std::cout << "corrected: " << s << " -> " << fixed_s << std::endl;
                    corrected.push_back(s);
                }
                fixed_line.push_back(fixed_s);
            }
            else{
                if(std::find(deleted.begin(), deleted.end(), s) == deleted.end()){
                    std::cout << "deleted: " << s << std::endl;
                    deleted.push_back(s);
                }
            }
        }
        std::vector<std::pair<Document, Out>> docs;
        for (const Document& d: all_docs){
            docs.push_back(std::make_pair(d, relev(d, fixed_line)));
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