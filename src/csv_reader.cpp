#include "document.hpp"
#include <fstream>
#include <stdexcept>
#include <string>

std::vector<std::string> split(const std::string& s){
    std::vector<std::string> sp;
    std::string now = "";
    bool fl = false;
    for(char m: s){
        if (m == '\"'){
            fl = !fl;
        }
        else if (m != ',' || fl){
            now += m;
        }
        else{
            sp.push_back(now);
            now = "";
        }
    }
    sp.push_back(now);
    return sp;
}

std::vector<Document> CSVReader::read(const std::filesystem::path& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("cannot open file: " + path.string());
    }
    std::vector<Document> documents;
    std::string line;
    if (!std::getline(file, line)) {
        throw std::runtime_error("file is empty: " + path.string());
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    std::vector<std::string> headers = split(line);
    int tt = -1, cn = -1;
    for (std::size_t i = 0; i < headers.size(); ++i){
        if (headers[i] == "title"){
            if (tt != -1){
                throw std::runtime_error("more than 1 title in " + path.string());
            }
            tt = i;
        }
        else if(headers[i] == "content"){
            if (cn != -1){
                throw std::runtime_error("more than 1 content in " + path.string());
            }
            cn = i;
        }
    }
    if (tt == -1 || cn == -1){
        throw std::runtime_error("no title or content column in " + path.string());
    }
    while(std::getline(file, line)){
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if(line == ""){
            continue;
        }
        std::vector<std::string> spl_line = split(line);
        if (spl_line.size() <= static_cast<std::size_t>(cn) || spl_line.size() <= static_cast<std::size_t>(tt)){
            throw std::runtime_error("no title or content in one line in " + path.string());
        }
        Document doc;
        doc.name = spl_line[tt];
        doc.content = spl_line[cn];
        doc.path = path;
        documents.push_back(doc);
    }
    return documents;
}