#include "pgn_parser.hpp"
#include <boost/spirit/home/x3.hpp>
//#include <boost/spirit/home/x3/support/utility/position_cache.hpp>
#include <iostream>

int main() {
    using iterator_type = std::string::const_iterator;
    using position_cache = boost::spirit::x3::position_cache<std::vector<iterator_type>>;

    std::string input = "1. e4 e5 2. Nf3 Nc6 3. Bb5 a6";
    chessparse::ast::TokenList ast;

    position_cache positions;

    auto iter = input.begin();
    auto end = input.end();

    using namespace boost::spirit::x3;
    using parser::tokens;
    using parser::token_position_cache_tag;

    // Wrap parser with position cache in context
    auto const parser_with_cache = with<token_position_cache_tag>(std::ref(positions))[tokens];

    bool r = phrase_parse(iter, end, parser_with_cache, space, ast);

    if (r && iter == end) {
        std::cout << "Parsed " << ast.size() << " tokens:\n";

        for (auto const& t : ast) {
            // Retrieve iterator range from position cache
            auto range = positions.get(t);
            std::ptrdiff_t begin_offset = std::distance(input.begin(), range.first);
            std::ptrdiff_t end_offset   = std::distance(input.begin(), range.second);

            std::cout << "  [" << t.text << "] offsets: "
                      << begin_offset << "-" << end_offset << "\n";
        }
    } else {
        std::cout << "Parsing failed at: " << std::string(iter, end) << "\n";
    }
}

