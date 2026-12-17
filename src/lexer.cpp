#include "lexer.hpp"

namespace physexpr::detail {
    namespace {
        bool digit(char c) { return c >= '0' && c <= '9'; }
        bool letter(char c)
        {
            return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
        }
        constexpr std::string_view whitespace = " \t\r\n\f\v";
    }

    Token Lexer::next()
    {
        const auto previous = pos;
        auto peek = [&] { return pos < input.size() ? input[pos] : '\0'; };
        while (whitespace.find(peek()) != std::string_view::npos)
            ++pos;
        const auto start = pos;
        auto token = [&](Tag tag) {
            return Token {tag, {start, pos}, input.substr(start, pos - start), start != previous};
        };
        if (pos == input.size())
            return token(Tag::End);
        for (std::string_view symbol : {"×", "·", "∇", "ᵀ", "..", "==", "!=", "<=", ">=", "&&", "||"}) {
            if (input.substr(pos).starts_with(symbol)) {
                pos += symbol.size();
                return token(Tag::Symbol);
            }
        }
        const auto c = input[pos++];
        if (letter(c)) {
            while (letter(peek()) || digit(peek()))
                ++pos;
            return token(Tag::Name);
        }
        if (digit(c) || (c == '.' && digit(peek()) && !(start && (letter(input[start - 1]) || digit(input[start - 1]))))) {
            while (digit(peek()))
                ++pos;
            if (c != '.' && peek() == '.' && !input.substr(pos).starts_with("..")) {
                ++pos;
                while (digit(peek()))
                    ++pos;
            }
            if (peek() == 'e' || peek() == 'E') {
                ++pos;
                if (peek() == '+' || peek() == '-')
                    ++pos;
                if (!digit(peek()))
                    throw Diagnostic {{start, pos}, "expected exponent digits"};
                while (digit(peek()))
                    ++pos;
            }
            return token(Tag::Number);
        }
        if (c == '[') {
            while (pos < input.size() && peek() != ']') {
                if (peek() == '[')
                    throw Diagnostic {{pos, pos + 1}, "nested unit bracket"};
                ++pos;
            }
            if (pos == input.size())
                throw Diagnostic {{start, pos}, "expected ']'"};
            ++pos;
            if (input.substr(start + 1, pos - start - 2).find_first_not_of(whitespace) == std::string_view::npos)
                throw Diagnostic {{start, pos}, "empty unit"};
            return token(Tag::Unit);
        }
        if (c == '\'' || c == '"') {
            while (pos < input.size()) {
                if (input[pos++] != c)
                    continue;
                if (peek() != c)
                    return token(Tag::String);
                ++pos;
            }
            throw Diagnostic {{start, pos}, "unterminated string"};
        }
        if (std::string_view("+-*/^!<>(){},.:").find(c) != std::string_view::npos)
            return token(Tag::Symbol);
        throw Diagnostic {{start, pos}, "unexpected character"};
    }
}
