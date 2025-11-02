#include "Parser.hpp"

namespace PgnParser
{

// -----------------------------
// emit
// -----------------------------
inline Token emit(const Position& start,
                  const Position& end,
                  Token::Type type,
                  Token::Type underlying_type = Token::Type::None,
                  const std::string& text = "")
{
    Token tok;
    tok.start = start;
    tok.end = end;
    tok.type = type;
    tok.underlying_type = underlying_type;
    tok.text = text;
    return tok;
}

Parser::Parser(CharStream& cs, TokenRecipient& rec)
    : cs_{cs}, recipient_{rec}
{ }

void Parser::parse()
{
    // Header start pseudo-token
    Position pseudo = cs_.position();
    recipient_.accept(emit(pseudo, pseudo, Token::Type::StartNonTerminal, Token::Type::Header));

    std::string buffer;
    char c;
    while((c = cs_.advance()) != 0) {
        if(c == '[') {
            Position start = cs_.position();
            buffer += c;
            while((c = cs_.advance()) != ']' && c != 0) buffer += c;
            if(c == ']') buffer += c;
            Position end = cs_.position();
            recipient_.accept(emit(start, end, Token::Type::Header, Token::Type::None, buffer));
            buffer.clear();
        } else break;
    }

    // Header stop pseudo-token
    pseudo = cs_.position();
    recipient_.accept(emit(pseudo, pseudo, Token::Type::StopNonTerminal, Token::Type::Header));

    // Movetext start pseudo-token
    pseudo = cs_.position();
    recipient_.accept(emit(pseudo, pseudo, Token::Type::StartNonTerminal, Token::Type::MoveText));

    // Parse whitespace-delimited moves
    std::string word;
    Position start = cs_.position();
    while((c = cs_.advance()) != 0) {
        if(std::isspace(c)) {
            if(!word.empty()) {
                Position end = cs_.position();
                recipient_.accept(emit(start, end, Token::Type::MoveText, Token::Type::None, word));
                word.clear();
            }
            start = cs_.position();
        } else {
            if(word.empty()) start = cs_.position();
            word += c;
        }
    }
    if(!word.empty()) {
        Position end = cs_.position();
        recipient_.accept(emit(start, end, Token::Type::MoveText, Token::Type::None, word));
    }

    // Movetext stop pseudo-token
    pseudo = cs_.position();
    recipient_.accept(emit(pseudo, pseudo, Token::Type::StopNonTerminal, Token::Type::MoveText));

    // EOF
    pseudo = cs_.position();
    recipient_.accept(emit(pseudo, pseudo, Token::Type::EndOfFile));
}

} // namespace PgnParser 
