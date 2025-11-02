#pragma once

#include <string>
#include "Position.hpp"

namespace PgnParser
{

struct Token
{
    enum class Type
    {
        None = 0,
        Identifier,
        Number,
        String,
        Symbol,
        Comment,
        Header,
        MoveText,
        StartNonTerminal,
        StopNonTerminal,
        EndOfFile,
    };

    Type type;
    Type underlying_type;
    std::string text;
    Position start;
    Position end;
};

char const* getTokenName(Token::Type t);

} // namespace PgnParser 
