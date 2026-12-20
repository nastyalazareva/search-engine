#include "document.hpp"
#include <OpenXLSX.hpp>
#include <stdexcept>
#include <string>
#include <cstdint>

std::vector<Document> ExcelReader::read(const std::filesystem::path& path) const {
    OpenXLSX::XLDocument file;
    file.open(path.string());

    auto sheet = file.workbook().worksheet(1);
    std::vector<Document> documents;

    int titleCol = -1;
    int contentCol = -1;

    for (uint16_t col = 1; col <= sheet.columnCount(); ++col) {
        if (sheet.cell(1, col).value().type() != OpenXLSX::XLValueType::String) {
            continue;
        }
        std::string header = sheet.cell(1, col).value().get<std::string>();
        if (header == "title") {
            if (titleCol != -1) {
                throw std::runtime_error("more than 1 title in " + path.string());
            }
            titleCol = col;
        }
        if (header == "content") {
            if (contentCol != -1) {
                throw std::runtime_error("more than 1 content in " + path.string());
            }
            contentCol = col;
        }
    }

    if (titleCol == -1 || contentCol == -1) {
        throw std::runtime_error("no title or content column in " + path.string());
    }

    for (uint32_t row = 2; row <= sheet.rowCount(); ++row) {
        Document doc;
        OpenXLSX::XLCellValue title = sheet.cell(row, titleCol).value();
        OpenXLSX::XLCellValue content = sheet.cell(row, contentCol).value();
        if (title.type() == OpenXLSX::XLValueType::String) {
            doc.name = title.get<std::string>();
        }
        else if (title.type() == OpenXLSX::XLValueType::Integer) {
            doc.name = std::to_string(title.get<int64_t>());
        }
        if (content.type() == OpenXLSX::XLValueType::String) {
            doc.content = content.get<std::string>();
        }
        else if (content.type() == OpenXLSX::XLValueType::Integer) {
            doc.content = std::to_string(content.get<int64_t>());
        }
        if (doc.name == "" && doc.content == "") {
            continue;
        }
        doc.path = path;
        documents.push_back(doc);
    }

    file.close();
    return documents;
}