#include "chessparse/pgn_parser.hpp"
#include "chessparse/ast.hpp"
#include <iostream>
#include <cassert>

int main() {
    std::string pgn = R"(
[Event "Test Game"]
[White "Alice"]
[Black "Bob"]
1. e4 e5 2. Nf3 Nc6 1-0
)";

    chessparse::ast::Game g;
    bool ok = chessparse::parser::parse_game(pgn, g);
    assert(ok);

    std::cout << "Parsed " << g.moves.size() << " moves.\n";

    std::cout << "\nTags:\n";
    for (auto& t : g.tags) {
        std::cout << "  " << t.name << ": " << t.value
                  << " (line " << t.line
                  << ", column " << t.column << ")\n";
    }

    if (!g.moves.empty()) {
        auto& first_move = g.moves.front();
        auto& last_move  = g.moves.back();

        std::cout << "\nFirst move: " << first_move.san
                  << " (line " << first_move.line
                  << ", column " << first_move.column << ")\n";

        std::cout << "Last move: " << last_move.san
                  << " (line " << last_move.line
                  << ", column " << last_move.column << ")\n";
    }

    if (g.result) {
        std::cout << "\nResult: " << *g.result
                  << " (line " << (g.moves.empty() ? 0 : g.moves.back().line)
                  << ", column " << (g.moves.empty() ? 0 : g.moves.back().column) << ")\n";
    }

    return 0;
}

