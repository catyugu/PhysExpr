#include "lexer.hpp"
#include <utility>

namespace physexpr::detail {
    namespace {
        int precedence(std::string_view op)
        {
            if (op == "^")
                return 100;
            if (op == "*" || op == "/" || op == "×" || op == "·" || op == ":")
                return 70;
            if (op == "+" || op == "-")
                return 60;
            if (op == "<" || op == ">" || op == "<=" || op == ">=")
                return 50;
            if (op == "==" || op == "!=")
                return 40;
            if (op == "&&")
                return 30;
            if (op == "||")
                return 20;
            return -1;
        }

        class Parser {
            Tree tree;
            Lexer lexer;
            Token current;

            Token take() { return std::exchange(current, lexer.next()); }
            [[noreturn]] void fail(std::string message) const
            {
                throw Diagnostic {current.span, std::move(message)};
            }
            Token expect(std::string_view text)
            {
                if (current.text != text)
                    fail("expected '" + std::string(text) + "'");
                return take();
            }
            NodeId add(Kind kind, Span token, std::vector<NodeId> children = {}, Span span = {})
            {
                if (span.end == 0)
                    span = token;
                tree.nodes.push_back({kind, span, token, std::move(children)});
                return tree.nodes.size() - 1;
            }
            Span range(NodeId id) const { return tree.nodes[id].span; }

            NodeId sequence(Kind kind, Token open, std::string_view close, unsigned depth, std::vector<NodeId> items = {})
            {
                const auto begin = items.empty() ? open.span.begin : range(items.front()).begin;
                if (kind != Kind::Call || current.text != close) {
                    for (;;) {
                        items.push_back(expression(0, depth + 1));
                        if (current.text == close)
                            break;
                        if (current.text == ",")
                            take();
                        else if (kind == Kind::Call || !current.spaced || current.tag == Tag::End)
                            fail("expected separator or end of list");
                    }
                }
                const auto end = close.empty() ? range(items.back()).end : take().span.end;
                return add(kind, open.span, std::move(items), {begin, end});
            }

            NodeId prefix(unsigned depth)
            {
                const auto t = take();
                if (t.tag == Tag::Name)
                    return add(Kind::Name, t.span);
                if (t.tag == Tag::Number)
                    return add(Kind::Number, t.span);
                if (t.tag == Tag::String)
                    return add(Kind::String, t.span);
                if (t.text == "{")
                    return sequence(Kind::Array, t, "}", depth);
                if (t.text == "(") {
                    const auto child = expression(0, depth + 1);
                    const auto end = expect(")").span.end;
                    return add(Kind::Group, t.span, {child}, {t.span.begin, end});
                }
                if (t.text == "+" || t.text == "-" || t.text == "!" || t.text == "∇") {
                    auto op = t.span;
                    if (t.text == "∇" && (current.text == "·" || current.text == "×"))
                        op.end = take().span.end;
                    const auto child = expression(t.text == "∇" ? 110 : 90, depth + 1);
                    return add(Kind::Unary, op, {child}, {op.begin, range(child).end});
                }
                throw Diagnostic {t.span, "expected expression"};
            }

            NodeId expression(int minimum, unsigned depth)
            {
                if (depth > 128)
                    fail("expression nesting limit exceeded");
                auto lhs = prefix(depth);
                const auto begin = range(lhs).begin;
                for (;;) {
                    const auto op = current;
                    if (op.text == "(" && (tree.nodes[lhs].kind == Kind::Name || tree.nodes[lhs].kind == Kind::Member)) {
                        lhs = sequence(Kind::Call, take(), ")", depth, {lhs});
                    }
                    else if (op.text == "." || op.text == "..") {
                        const auto base = tree.nodes[lhs].kind;
                        if ((base != Kind::Name && base != Kind::Member) || (op.text == ".." && base != Kind::Member))
                            fail("expected qualified name");
                        take();
                        if (current.tag != Tag::Name && current.tag != Tag::Number)
                            fail("expected component");
                        if (current.tag == Tag::Number && current.text.find_first_not_of("0123456789") != std::string_view::npos)
                            fail("expected integer index");
                        const auto member = take();
                        const auto rhs = add(member.tag == Tag::Name ? Kind::Name : Kind::Number, member.span);
                        lhs = add(op.text == "." ? Kind::Member : Kind::Expansion, op.span, {lhs, rhs}, {begin, member.span.end});
                    }
                    else if (op.tag == Tag::Unit || op.text == "ᵀ") {
                        if (op.tag == Tag::Unit && minimum > 80)
                            break;
                        take();
                        lhs = add(op.tag == Tag::Unit ? Kind::Unit : Kind::Unary, op.span, {lhs}, {begin, op.span.end});
                    }
                    else {
                        const auto bp = precedence(op.text);
                        if (bp < minimum)
                            break;
                        take();
                        const auto rhs = expression(bp + (op.text == "^" ? 0 : 1), depth + 1);
                        lhs = add(Kind::Binary, op.span, {lhs, rhs}, {begin, range(rhs).end});
                    }
                }
                return lhs;
            }

        public:
            explicit Parser(std::string_view source)
                : tree {std::string(source), {}}
                , lexer(tree.source)
                , current(lexer.next())
            {
            }
            Tree run(Input mode)
            {
                if (mode == Input::List)
                    sequence(Kind::List, {Tag::Symbol, {current.span.begin, current.span.begin}, {}, false}, "", 0);
                else
                    expression(0, 0);
                if (current.tag != Tag::End)
                    fail("unexpected trailing token");
                return std::move(tree);
            }
        };
    }
}
namespace physexpr {
    ParseResult parse(std::string_view source, Input input)
    {
        try {
            return detail::Parser(source).run(input);
        }
        catch (const Diagnostic& error) {
            return error;
        }
    }
}
