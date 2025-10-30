#include "chessparse/pgn_parser.hpp"
#include "chessparse/ast.hpp"
#include <boost/spirit/home/x3.hpp>
#include <boost/spirit/home/x3/support/utility/position_iterator.hpp>
#include <boost/fusion/include/adapt_struct.hpp>

BOOST_FUSION_ADAPT_STRUCT(chessparse::ast::Tag, name, value, line, column)
BOOST_FUSION_ADAPT_STRUCT(chessparse::ast::Move, san, line, column)
BOOST_FUSION_ADAPT_STRUCT(chessparse::ast::Game, tags, moves, result, result_line, result_column)

namespace chessparse::parser {

namespace x3 = boost::spirit::x3;
using namespace ast;

// Iterator with line/column tracking
using pos_iterator = boost::spirit::x3::position_iterator<std::string::const_iterator>;

// --- Quoted string parser ---
namespace detail {
    x3::rule<class quoted_string, std::string> const quoted_string = "quoted_string";
    auto const quoted_string_def =
        x3::lexeme[
            '"' >> *( ('\\' >> x3::char_("\"\\")) | (x3::char_ - '"') ) >> '"'
        ];
    BOOST_SPIRIT_DEFINE(quoted_string)
}

// --- Spirit rules ---
namespace spirit {

x3::rule<class tag, Tag> const tag = "tag";
x3::rule<class move, Move> const move = "move";
x3::rule<class result, std::string> const result = "result";
x3::rule<class game, Game> const game = "game";

// Semantic action to record line/col
auto record_position = [](auto& ctx) {
    auto& t = x3::_attr(ctx);
    auto& it = x3::_where(ctx).begin();
    t.line   = it.position().line;
    t.column = it.position().column;
};

// Tag parser
auto const tag_def =
    x3::lexeme[
        '[' >> +(x3::char_ - ' ') >> ' ' >> detail::quoted_string >> ']'
    ] [record_position];

// Move parser
auto const move_def =
    x3::lexeme[+~x3::char_(" \n\r\t")]
    [record_position];

// Result parser
auto const result_def =
    (x3::string("1-0") | x3::string("0-1") | x3::string("1/2-1/2") | x3::string("*"))
    [([](auto& ctx){
        auto& g = x3::_val(ctx);
        auto& it = x3::_where(ctx).begin();
        g.result = x3::_attr(ctx);
        g.result_line = it.position().line;
        g.result_column = it.position().column;
    })];

// Game parser
auto const game_def = *(tag) >> +move >> -result;

BOOST_SPIRIT_DEFINE(tag, move, result, game)

} // namespace spirit

// --- Public interface ---
bool parse_game(const std::string& input, Game& out) {
    pos_iterator first(input.begin(), input.end(), "input.pgn");
    pos_iterator last(input.end(), input.end(), "input.pgn");
    return phrase_parse(first, last, spirit::game, x3::space, out);
}

std::vector<Game> parse_games(const std::string& buffer) {
    std::vector<Game> games;
    pos_iterator first(buffer.begin(), buffer.end(), "input.pgn");
    pos_iterator last(buffer.end(), buffer.end(), "input.pgn");

    while (first != last) {
        Game g;
        if (phrase_parse(first, last, spirit::game, x3::space, g)) {
            games.push_back(std::move(g));
        } else {
            break;
        }
    }
    return games;
}

} // namespace chessparse::parser

