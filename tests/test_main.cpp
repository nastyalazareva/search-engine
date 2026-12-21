#include <cassert>
#include "tokenizer.hpp"
#include "relevance.hpp"
#include "document.hpp"
#include <utility>
#include <stdexcept>
#include <vector>
#include <string>
#include "spellchecker.hpp"
#include "parseline.hpp"
#include <filesystem>
void testTokenizerSplitsPunctuation(){
    std::vector<std::string> result = tokenize("Self-defined, isn't it?");
    std::vector<std::string> expected{"self", "defined", "isnt", "it"};
    assert(result == expected);
}
void testTokenizerLowerUpper(){
    std::vector<std::string> result = tokenize("Cat CAT cat");
    std::vector<std::string> expected{"cat", "cat", "cat"};
    assert(result == expected);
}
void testTokenizerNumbers(){
    std::vector<std::string> result = tokenize("abc123 x9");
    std::vector<std::string> expected{"abc123", "x9"};
    assert(result == expected);
}
void testTokenizerEmpty(){
    std::vector<std::string> result = tokenize("");
    std::vector<std::string> expected{};
    assert(result == expected);
}
void testTokenizerNoLetters(){
    std::vector<std::string> result = tokenize("!!! ..");
    std::vector<std::string> expected{};
    assert(result == expected);
}
void testRelevSimple(){
    Document d;
    d.content = "The cat drinks milk, then the cat sleeps. And again the cat asks for milk!";
    Out result = relev(d, std::vector<std::string>{"cat", "milk"});
    std::vector<std::pair<std::string, int>> expected{std::make_pair("cat", 3), std::make_pair("milk", 2)};
    assert(result.words == expected);
    assert(result.sum() == 5);
    assert(result.all_tok == 15);
}
void testRelevReverse(){
    Document d;
    d.content = "The cat drinks milk, then the cat sleeps. And again the cat asks for milk!";
    Out result = relev(d, std::vector<std::string>{"milk", "cat"});
    std::vector<std::pair<std::string, int>> expected{std::make_pair("milk", 2), std::make_pair("cat", 3)};
    assert(result.words == expected);
    assert(result.sum() == 5);
    assert(result.all_tok == 15);
}
void testRelevRepeat(){
    Document d;
    d.content = "The cat drinks milk, then the cat sleeps. And again the cat asks for milk!";
    Out result = relev(d, std::vector<std::string>{"cat", "cat"});
    std::vector<std::pair<std::string, int>> expected{std::make_pair("cat", 3)};
    assert(result.words == expected);
    assert(result.sum() == 3);
    assert(result.all_tok == 15);
}
void testRelevAbsent(){
    Document d;
    d.content = "The cat drinks milk, then the cat sleeps. And again the cat asks for milk!";
    Out result = relev(d, std::vector<std::string>{"dog"});
    std::vector<std::pair<std::string, int>> expected{std::make_pair("dog", 0)};
    assert(result.words == expected);
    assert(result.sum() == 0);
    assert(result.all_tok == 15);
}
void testCSVReader(){
    CSVReader reader;
    std::vector<Document> result = reader.read("data/pets.csv");
    std::vector<Document> expected;
    Document d1;
    d1.name = "Cat and milk";
    d1.content = "The cat drinks milk, then the cat sleeps. And again the cat asks for milk!";
    d1.path = "data/pets.csv";
    Document d2;
    d2.name = "Walk";
    d2.content = "The dog walks in the yard and the cat watches the dog from the window.";
    d2.path = "data/pets.csv";
    expected.push_back(d1);
    expected.push_back(d2);
    assert(expected == result);
}
void testJSONReader(){
    JsonReader reader;
    std::vector<Document> result = reader.read("data/pets.json");
    std::vector<Document> expected;
    Document d1;
    d1.name = "Cat and milk";
    d1.content = "The cat drinks milk, then the cat sleeps. And again the cat asks for milk!";
    d1.path = "data/pets.json";
    Document d2;
    d2.name = "Walk";
    d2.content = "The dog walks in the yard and the cat watches the dog from the window.";
    d2.path = "data/pets.json";
    expected.push_back(d1);
    expected.push_back(d2);
    assert(expected == result);
}
void testExcelReader(){
    ExcelReader reader;
    std::vector<Document> result = reader.read("data/pets.xlsx");
    std::vector<Document> expected;
    Document d1;
    d1.name = "Cat and milk";
    d1.content = "The cat drinks milk, then the cat sleeps. And again the cat asks for milk!";
    d1.path = "data/pets.xlsx";
    Document d2;
    d2.name = "Walk";
    d2.content = "The dog walks in the yard and the cat watches the dog from the window.";
    d2.path = "data/pets.xlsx";
    expected.push_back(d1);
    expected.push_back(d2);
    assert(expected == result);
}
void testMakeReaderCSV(){
    assert(dynamic_cast<CSVReader*>(makeReader("data/pets.csv").get()) != nullptr);
}
void testMakeReaderJSON(){
    assert(dynamic_cast<JsonReader*>(makeReader("data/pets.json").get()) != nullptr);
}
void testMakeReaderExcel(){
    assert(dynamic_cast<ExcelReader*>(makeReader("data/pets.xlsx").get()) != nullptr);
}
void testSpellChecker(){
    CSVReader reader;
    Check checker(reader.read("data/pets.csv"));
    assert(checker.check_word("cat") == "cat");
    assert(checker.check_word("milc") == "milk");
    assert(checker.check_word("dkm") == "dog");
    assert(checker.check_word("zzzz") == "");
}
void testMakeReadertxt(){
    bool thrown = false;
    try {
        makeReader("data/pets.txt");
    }
    catch (const std::exception&) {
        thrown = true;
    }
    assert(thrown);
}
void testParseAll(){
    const char* args[] = {"search", "--docs", "data/pets.csv", "--query", "cat", "--top", "2"};
    Parse p(7, const_cast<char**>(args));
    assert(p.files == std::vector<std::filesystem::path>{"data/pets.csv"});
    assert(p.line == "cat");
    assert(p.top == 2);
}
void testParseReverse(){
    const char* args[] = {"search", "--query", "cat", "--docs", "data/pets.csv", "a.json"};
    Parse p(6, const_cast<char**>(args));
    std::vector<std::filesystem::path> expected{"data/pets.csv", "a.json"};
    assert(p.files == expected);
    assert(p.line == "cat");
    assert(p.top == -1);
}
void testParseWrongTop(){
    const char* args[] = {"search", "--docs", "a.csv", "--query", "cat", "--top", "0"};
    std::string message;
    try{
        Parse p(7, const_cast<char**>(args));
    }
    catch(const std::exception& e){
        message = e.what();
    }
    assert(message == "Top must be >0");
}
void testParseNoQuery(){
    const char* args[] = {"search", "--docs", "a.csv", "--top", "2"};
    std::string message;
    try{
        Parse p(5, const_cast<char**>(args));
    }
    catch(const std::exception& e){
        message = e.what();
    }
    assert(message == "No text for searching");
}
void testParseNoFiles(){
    const char* args[] = {"search", "--top", "2"};
    std::string message;
    try{
        Parse p(3, const_cast<char**>(args));
    }
    catch(const std::exception& e){
        message = e.what();
    }
    assert(message == "No files");
}

int main(){
    testTokenizerSplitsPunctuation();
    testTokenizerNumbers();
    testTokenizerNoLetters();
    testTokenizerLowerUpper();
    testTokenizerEmpty();
    testRelevSimple();
    testRelevReverse();
    testRelevRepeat();
    testRelevAbsent();
    testCSVReader();
    testExcelReader();
    testJSONReader();
    testMakeReaderCSV();
    testMakeReaderExcel();
    testMakeReaderJSON();
    testMakeReadertxt();
    testSpellChecker();
    testParseAll();
    testParseNoQuery();
    testParseReverse();
    testParseWrongTop();
    testParseNoFiles();
    return 0;
}