#include "document.hpp"
#include "tokenizer.hpp"
#include <iostream>
#include "relevance.hpp"
#include "parseline.hpp"

int main(int argc, char* argv[]) {
    try{
        Parse p(argc, argv);
        std::cout << "Files: \n";
        for (std::size_t i = 0; i < p.docs.size(); ++i){
            std::cout << p.docs[i] << std::endl;
        }
        std::cout << "Query: " << p.line << std::endl;
        if (p.top != -1){
            std::cout << "Top: " << p.top << std::endl;
        }
        else{
            std::cout << "No top" << std::endl;
        }
    }
    catch(const std::exception& e){
        std::cerr << "error: " << e.what() << std::endl;
        return 1;
    }
}