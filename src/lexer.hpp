#pragma once
#include <physexpr/syntax.hpp>

namespace physexpr::detail {
    enum class Tag { End,
        Number,
        Name,
        String,
        Unit,
        Symbol };
    struct Token {
        Tag tag;
        Span span;
        std::string_view text;
        bool spaced;
    };

    class Lexer {
    public:
        explicit Lexer(std::string_view source)
            : input(source)
        {
        }
        Token next();

    private:
        std::string_view input;
        std::size_t pos = 0;
    };
}
