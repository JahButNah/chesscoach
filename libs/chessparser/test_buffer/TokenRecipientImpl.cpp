#include <iostream>

#include "TokenRecipientImpl.hpp"

namespace PgnParser
{

void TokenRecipientImpl::accept(Token t)
{
    std::cout << getTokenName(t.type)
              << " [" << t.text << "] "
              << "{(" << t.start.line << ':' << t.start.column << '/' << t.start.char_column
              << ")-(" << t.end.line << ':' << t.end.column << '/' << t.end.char_column
              << ")}\n";
}

} // namespace PgnParser 
