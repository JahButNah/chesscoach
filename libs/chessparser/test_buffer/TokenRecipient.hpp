#pragma once

#include "Token.hpp"

namespace PgnParser
{

struct TokenRecipient
{
    virtual void accept(Token t) = 0;
};

} // namespace PgnParser 
