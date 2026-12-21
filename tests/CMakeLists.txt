add_executable(tests test_main.cpp)
target_link_libraries(tests PRIVATE search_lib)
target_compile_options(tests PRIVATE -Wall -Wextra)    
add_test(NAME all_tests COMMAND tests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})