#pragma once
#include "pgn_visitor.hpp"

class MyVisitor : public PGNVisitor {
    Game current_game;

public:
    VisitorResponse on_tag(const std::string& name, const std::string& value) override {
        current_game.tags.push_back({name, value});
        return {true, ""};
    }

    VisitorResponse on_move_number(const std::string& number) override {
        // Ignore move numbers for now
        return {true, ""};
    }

    VisitorResponse on_move(const std::string& san) override {
        current_game.moves.push_back({san});
        return {true, ""};
    }

    VisitorResponse on_result(const std::string& res) override {
        current_game.result = res;
        return {true, ""};
    }

    const Game& get_game() const { return current_game; }
};

