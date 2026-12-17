#include <cexpr/syntax.hpp>

int main()
{
    return std::holds_alternative<cexpr::Tree>(cexpr::parse("2[mm]+L")) ? 0 : 1;
}
