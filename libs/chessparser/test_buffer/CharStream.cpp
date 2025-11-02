#include "CharStream.hpp"

namespace PgnParser
{

CharStream::CharStream(DoubleBuffer& db, Position& pos)
    : db_{db}, pos_{pos}
{ }

uint8_t CharStream::advance()
{
    uint8_t ch = static_cast<uint8_t>(db_.getByte());
    pos_.advance(ch);
    if(!ch) return 0;

#if 0
    size_t seq_len = utf8_sequence_length(ch);
    for(size_t i = 1; i < seq_len; ++i) {
        uint8_t cont = static_cast<uint8_t>(db_.getByte());
        pos_.advance(cont);
    }
#endif

    return ch;
}

size_t CharStream::utf8_sequence_length(uint8_t lead) const {
    if((lead & 0x80) == 0) return 1;
    else if((lead & 0xE0) == 0xC0) return 2;
    else if((lead & 0xF0) == 0xE0) return 3;
    else if((lead & 0xF8) == 0xF0) return 4;
    return 1;
}

} // namespace PgnParser 
