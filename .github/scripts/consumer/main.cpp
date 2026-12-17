#include <physexpr/syntax.hpp>

int main()
{
    return std::holds_alternative<physexpr::Tree>(physexpr::parse("2[mm]+L")) ? 0 : 1;
}
