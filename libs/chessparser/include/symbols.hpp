#pragma once
#include <unordered_map>
#include <string>

namespace chessparse::symbols {

enum class Piece { KING, QUEEN, ROOK, BISHOP, KNIGHT, PAWN, UNKNOWN };

// map variant letters to canonical Piece
Piece lookup_piece_symbol(const std::string& s);

}  // namespace chessparse::symbols

