#pragma once

#include "CharStream.hpp"
#include "TokenRecipient.hpp"

namespace PgnParser
{

class Parser
{
    public:
        Parser() = delete;
        Parser(CharStream& cs, TokenRecipient& rec);
        Parser(Parser const&) = delete;
        Parser(Parser&&) = delete;
        ~Parser() = default;

        void parse();

    private:
        CharStream& cs_;
        TokenRecipient& recipient_;
};

} // namespace PgnParser 
