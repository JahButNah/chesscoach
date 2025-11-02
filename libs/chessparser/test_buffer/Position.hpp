#pragma once

#include <cstdint>

namespace PgnParser
{

// -----------------------------
// Position
// -----------------------------
struct Position {
    size_t byte_offset = 0;
    size_t char_offset = 0;
    size_t line = 1;
    size_t column = 0;
    size_t char_column = 0;

    void advance(uint8_t ch) noexcept {
        switch(ch >> 6) {
            case 0: // ASCII
            case 1: // ASCII variant
            case 3: // UTF-8 lead byte
                ++char_offset;
                ++char_column;
                ++column;
                break;
            case 2: // continuation byte
                break;
            default: break;
        }
        if(ch == '\n') {
            ++line;
            column = 1;
            char_column = 1;
        }
        ++byte_offset;
    }
};

} // namespace PgnParser 
