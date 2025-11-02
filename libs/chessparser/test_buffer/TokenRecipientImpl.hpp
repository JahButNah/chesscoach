#pragma once

#include "TokenRecipient.hpp"

namespace PgnParser
{

struct TokenRecipientImpl : public TokenRecipient
{
    void accept(Token t) override;
};

} // namespace PgnParser 
