#pragma once
#include <string>
#include <vector>
#include <optional>

namespace chessparse::visitor {

struct Tag {
    std::string name;
    std::string value;
    size_t line = 0;
    size_t column = 0;
};

struct Move {
    std::string san;
    size_t line = 0;
    size_t column = 0;
    // future: optional RAVs
};

struct Game {
    std::vector<Tag> tags;
    std::vector<Move> moves;
    std::optional<std::string> result;
};

enum class VisitorAction { ACCEPT, REJECT };

class PGNVisitor {
public:
    Game game;

    // Called by parser for each tag
    VisitorAction on_tag(const Tag& t) {
        game.tags.push_back(t);
        return VisitorAction::ACCEPT;
    }

    // Called by parser for each move
    VisitorAction on_move(const Move& m) {
        game.moves.push_back(m);
        return VisitorAction::ACCEPT;
    }

    // Called at end of game
    VisitorAction on_result(const std::string& r) {
        game.result = r;
        return VisitorAction::ACCEPT;
    }
};

} // namespace chessparse::visitor

