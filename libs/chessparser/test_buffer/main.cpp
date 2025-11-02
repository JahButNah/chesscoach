#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <future>
#include <atomic>
#include <string>
#include <cctype>
#include <memory>

#include "FileBufferProvider.hpp"
#include "TokenRecipientImpl.hpp"
#include "Parser.hpp"

// -----------------------------
// Main / test
// -----------------------------
int main() {
    PgnParser::FileBufferProvider provider("sample.pgn"); // adjust path
    PgnParser::DoubleBuffer db(provider);
    PgnParser::Position pos;
    PgnParser::CharStream cs(db, pos);
    PgnParser::TokenRecipientImpl recipient;
    PgnParser::Parser parser(cs, recipient);

    parser.parse();
    return 0;
}

