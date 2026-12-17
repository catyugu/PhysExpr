#pragma once

#include <physexpr/export.hpp>
#include <cstddef>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace physexpr {

    struct Span {
        std::size_t begin, end;
    };

    enum class Kind {
        Number,
        Name,
        String,
        Group,
        Unary,
        Binary,
        Unit,
        Call,
        Array,
        Member,
        Expansion,
        List
    };

    using NodeId = std::size_t;

    // Children are indices in Tree::nodes, in source order. The root is last.
    struct Node {
        Kind kind;
        Span span;
        Span token;
        std::vector<NodeId> children;
    };

    struct Tree {
        std::string source;
        std::vector<Node> nodes;

        std::string_view text(Span span) const
        {
            return std::string_view(source).substr(span.begin, span.end - span.begin);
        }
    };

    struct Diagnostic {
        Span span;
        std::string message;
    };

    enum class Input { Expression,
        List };
    using ParseResult = std::variant<Tree, Diagnostic>;

    PHYSEXPR_API ParseResult parse(std::string_view source, Input input = Input::Expression);
}
