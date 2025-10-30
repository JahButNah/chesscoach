#pragma once
#include <string>
#include <vector>

namespace chessparse::ast {

struct Tag {
    std::string name;
    std::string value;
    size_t line = 0;
    size_t column = 0;
};

struct Move {
    std::string san; // the raw SAN/token for now
    size_t line = 0;
    size_t column = 0;
};

struct Game {
    std::vector<Tag> tags;
    std::vector<Move> moves;
    std::string result;
    size_t result_line = 0;
    size_t result_column = 0;
};

} // namespace chessparse::ast

