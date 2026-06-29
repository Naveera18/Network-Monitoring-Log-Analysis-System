cmake_minimum_required(VERSION 3.10)
project(NetworkLogAnalyzer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# core sources (exclude main.cpp)
set(CORE_SOURCES
    src/Analyzer.cpp
    src/Exporter.cpp
    src/Parser.cpp
    src/Search.cpp
    src/RuntimeConfig.cpp
)

add_library(core STATIC ${CORE_SOURCES})

add_executable(NetworkLogAnalyzer src/main.cpp)
target_link_libraries(NetworkLogAnalyzer PRIVATE core)

# Tests
enable_testing()
add_executable(NetworkLogAnalyzerTests tests/test_basic.cpp)
target_link_libraries(NetworkLogAnalyzerTests PRIVATE core)
add_test(NAME basic-tests COMMAND NetworkLogAnalyzerTests)

# Install targets
install(TARGETS NetworkLogAnalyzer DESTINATION bin)
install(FILES README.md DESTINATION .)