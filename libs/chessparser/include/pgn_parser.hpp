#pragma once
#include "ast.hpp"
#include <string>
#include <vector>

namespace chessparse::parser {

bool parse_game(const std::string& input, ast::Game& out);
std::vector<ast::Game> parse_games(const std::string& buffer);

} // namespace chessparse::parser

