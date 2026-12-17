#include <physexpr/syntax.hpp>
#include <iostream>

int main(int argc, char** argv)
{
    auto result = physexpr::parse(argc > 1 ? argv[1] : "400[W/(m*K)]*(1-0.003[1/K]*(T-300[K]))");
    if (auto* error = std::get_if<physexpr::Diagnostic>(&result)) {
        std::cerr << error->span.begin << ": " << error->message << '\n';
        return 1;
    }
    const auto& tree = std::get<physexpr::Tree>(result);
    for (const auto& node : tree.nodes)
        std::cout << tree.text(node.span) << '\n';
}
