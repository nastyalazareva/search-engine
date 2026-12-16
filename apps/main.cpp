#include "document.hpp"
#include "tokenizer.hpp"
#include <iostream>
#include "relevance.hpp"

int main() {
    JsonReader json;
    auto s = json.read("./data/pets.json");
    std::cout << relev(s[0], "cat milk");
}