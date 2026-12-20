#include "document.hpp"
#include <stdexcept>
std::unique_ptr<DocumentReader> makeReader(const std::filesystem::path& path){
    std::string type = path.extension().string();
    if (type == ".csv"){
        return std::make_unique<CSVReader>();
    }
    else if (type == ".json"){
        return std::make_unique<JsonReader>();
    }
    else if (type == ".xlsx"){
        return std::make_unique<ExcelReader>();
    }
    else{
        throw std::runtime_error(path.string() + " is not csv/json/xlsx");
    }
}