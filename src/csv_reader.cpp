
#include "document.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

std::vector<Document> CSVReader::read(const std::filesystem::path& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open CSV file");
    }

    std::vector<Document> documents;
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        std::stringstream ss(line);

        Document doc;

        std::getline(ss, doc.name, ',');
        std::getline(ss, doc.content);

        doc.path = path;

        documents.push_back(doc);
    }

    return documents;
}
