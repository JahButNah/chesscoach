#pragma once

#include "DoubleBuffer.hpp"
#include "Position.hpp"

namespace PgnParser
{

class CharStream
{
    public:
        CharStream() = delete;
        CharStream(DoubleBuffer& db, Position& pos);
        CharStream(CharStream const&) = delete;
        CharStream(CharStream&&) = delete;
        ~CharStream() {}
        CharStream& operator=(CharStream const&) = delete;
        CharStream& operator=(CharStream&&) = delete;

        uint8_t advance();
        Position position() const { return pos_; }

    private:
        size_t utf8_sequence_length(uint8_t lead) const;

        DoubleBuffer& db_;
        Position& pos_;
};

} // namespace PgnParser 
