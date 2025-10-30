#include "chessparse/symbols.hpp"
#include <unordered_map>

namespace chessparse::symbols {

Piece lookup_piece_symbol(const std::string& s) {
    static const std::unordered_map<std::string, Piece> map = {
        {"K", Piece::KING}, {"Q", Piece::QUEEN}, {"R", Piece::ROOK},
        {"B", Piece::BISHOP}, {"N", Piece::KNIGHT},
        // add §17 variants here, UTF-8 etc.
    };

    auto it = map.find(s);
    return it != map.end() ? it->second : Piece::UNKNOWN;
}

}  // namespace chessparse::symbols

