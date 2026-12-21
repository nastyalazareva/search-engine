cmake_minimum_required(VERSION 3.14)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
project(SearchEngine LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
set(OPENXLSX_CREATE_DOCS OFF CACHE BOOL "OPENXLSX_CREATE_DOCS" FORCE)
set(OPENXLSX_BUILD_SAMPLES OFF CACHE BOOL "OPENXLSX_BUILD_SAMPLES" FORCE)
set(OPENXLSX_BUILD_TESTS OFF CACHE BOOL "OPENXLSX_BUILD_TESTS" FORCE)
FetchContent_Declare(OpenXLSX
    GIT_REPOSITORY https://github.com/troldal/OpenXLSX.git
    GIT_TAG v0.5.1
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(OpenXLSX)

FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
    rapidfuzz
    GIT_REPOSITORY https://github.com/rapidfuzz/rapidfuzz-cpp.git
    GIT_TAG v3.3.2
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(rapidfuzz)

add_library(search_lib src/excel_reader.cpp src/json_reader.cpp src/csv_reader.cpp src/tokenizer.cpp src/relevance.cpp
src/make_reader.cpp src/parser.cpp src/spellchecker.cpp)
target_include_directories(search_lib PUBLIC include)
target_link_libraries(search_lib
    PRIVATE
        OpenXLSX::OpenXLSX
        nlohmann_json::nlohmann_json
        rapidfuzz::rapidfuzz
)
target_compile_options(search_lib PRIVATE -Wall -Wextra)
add_subdirectory(apps)
enable_testing()
add_subdirectory(tests)