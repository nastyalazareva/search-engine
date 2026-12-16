#include "document.hpp"
#include "tokenizer.hpp"
#include <iostream>
#include "relevance.hpp"

int main() {
    std::unique_ptr<DocumentReader> reader = makeReader("./data/pets.xlsx");
    std::cout << reader->read("./data/pets.xlsx")[0].content << std::endl;
    std::unique_ptr<DocumentReader> reader2 = makeReader("./data/pets.csv");
    std::cout << reader2->read("./data/pets.csv")[0].content << std::endl;
    std::unique_ptr<DocumentReader> reader3 = makeReader("./data/pets.json");
    std::cout << reader3->read("./data/pets.json")[0].content << std::endl;
    std::unique_ptr<DocumentReader> reader4 = makeReader("./data/pets.txt");
    std::cout << reader4->read("./data/pets.txt")[0].content << std::endl;
}