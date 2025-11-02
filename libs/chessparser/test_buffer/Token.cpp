#include "Token.hpp"

namespace PgnParser
{

struct TokenName { Token::Type token; const char* name; };

TokenName token_names[] = {
#define E(t) { Token::Type::t, #t }
    E(None),
    E(Identifier),
    E(Number),
    E(String),
    E(Symbol),
    E(Comment),
    E(Header),
    E(MoveText),
    E(StartNonTerminal),
    E(StopNonTerminal),
    E(EndOfFile)
#undef E
};

char const* getTokenName(Token::Type t)
{
    for(auto& tn : token_names)
        if(tn.token == t)
            return tn.name;
    return "Unknown";
}

} // namespace PgnParser 
