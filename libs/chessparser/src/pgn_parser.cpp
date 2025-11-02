#include "pgn_parser.hpp"
#include <boost/spirit/home/x3.hpp>
#include <boost/spirit/home/x3/support/utility/annotate_on_success.hpp>

namespace chessparse::parser {
    namespace x3 = boost::spirit::x3;
    using namespace chessparse::ast;

    // Rule definitions
    const x3::rule<class token, Token> token = "token";
    const x3::rule<class tokens, TokenList> tokens = "tokens";

    // Token parser: one or more non-space characters
    auto const token_def = x3::lexeme[+(~x3::space)];

    // Tokens parser: one or more tokens
    auto const tokens_def = +token;

#if 0
    // Hook for X3 on_success annotation
    void annotate_position::on_success(auto const& first, auto const& last,
                                       auto& ast, auto const& context)
    {
        // Get position cache from parser context
        auto& cache = x3::get<token_position_cache_tag>(context).get();
        cache.annotate(ast, first, last);  // store iterators for this AST node
    }
#endif

    BOOST_SPIRIT_DEFINE(token, tokens)
}

