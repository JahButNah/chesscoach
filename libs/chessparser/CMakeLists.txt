cmake_minimum_required(VERSION 3.20)
cmake_policy(SET CMP0167 NEW)

project(ChessParser LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library sources
set(CHESSPARSER_HEADERS
    include/ast.hpp
    include/normalization.hpp
    include/pgn_parser.hpp
    include/pgn_visitor.hpp
    include/symbols.hpp
)

set(CHESSPARSER_SOURCES
    src/normalization.cpp
    src/pgn_parser.cpp
    src/symbols.cpp
)

# Find Boost (header-only)
find_package(Boost REQUIRED)

# Create the library
add_library(chessparser STATIC ${CHESSPARSER_SOURCES} ${CHESSPARSER_HEADERS})

# Include directories for this library
target_include_directories(chessparser
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link Boost include paths via interface target
target_link_libraries(chessparser PUBLIC Boost::boost)

# ------------------------------
# Optional: Tests
enable_testing()
find_package(Catch2 REQUIRED)

add_executable(test_chessparser
    tests/test_basic_parse.cpp
)

# Include dirs for test executable
target_include_directories(test_chessparser
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link library + Catch2
target_link_libraries(test_chessparser
    PRIVATE
        chessparser
        Catch2::Catch2WithMain
)

add_test(NAME ChessParserTest COMMAND test_chessparser)

