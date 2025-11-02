#pragma once
#include <string>
#include <vector>
#include <boost/spirit/home/x3.hpp>
#include <boost/spirit/home/x3/support/ast/position_tagged.hpp>
#include <boost/fusion/include/adapt_struct.hpp>

namespace chessparse::ast {

// Token struct (inherits position_tagged, text stored)
struct Token : boost::spirit::x3::position_tagged {
    std::string text;
};

using TokenList = std::vector<Token>;

} // namespace chessparse::ast

// Adapt Token for X3 (only text is adapted)
BOOST_FUSION_ADAPT_STRUCT(
    chessparse::ast::Token,
    text
)

namespace chessparse::parser {
    namespace x3 = boost::spirit::x3;

    // Parser rules
    extern const x3::rule<class token, ast::Token> token;
    extern const x3::rule<class tokens, ast::TokenList> tokens;

    // Tag type for position cache in context
    struct token_position_cache_tag;

    // Annotation handler
    struct annotate_position
    {
        template <typename T, typename Iterator, typename Context>
        inline void on_success(Iterator const& first, Iterator const& last,
                               T& ast, Context const& context)
        {
            // Get position cache from parser context
            auto& cache = x3::get<token_position_cache_tag>(context).get();
            cache.annotate(ast, first, last);  // store iterators for this AST node
        }
    };
}

