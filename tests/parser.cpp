#include <physexpr/syntax.hpp>
#include <iostream>

using namespace physexpr;

std::string render(const Tree& tree, NodeId id)
{
    const auto& n = tree.nodes.at(id);
    std::string out(tree.text(n.token));
    if (n.kind == Kind::Group)
        out = "group";
    if (n.kind == Kind::Call)
        out = "call";
    if (n.kind == Kind::Array)
        out = "array";
    if (n.kind == Kind::List)
        out = "list";
    if (n.children.empty())
        return out;
    out += "(";
    for (const auto child : n.children) {
        out += render(tree, child);
        out += ",";
    }
    out.back() = ')';
    return out;
}

int main()
{
    int errors = 0;
    auto check = [&](std::string_view expr, std::string_view expected, Input input = Input::Expression) {
        const auto result = parse(expr, input);
        const auto* tree = std::get_if<Tree>(&result);
        const auto actual = tree ? render(*tree, tree->nodes.size() - 1) : std::get<Diagnostic>(result).message;
        if (!tree || actual != expected) {
            std::cerr << expr << " -> " << actual << " expected " << expected << '\n';
            ++errors;
        }
    };
    check("1/2[m]", "/(1,[m](2))");
    check("(1/2)[m]", "[m](group(/(1,2)))");
    check("-2^2[kg][m]", "[m]([kg](-(^(2,2))))");
    check("2^-3^2", "^(2,-(^(3,2)))");
    check("0<x<1", "<(<(0,x),1)");
    check("!a||b&&c==d+e*f", "||(!(a),&&(b,==(c,+(d,*(e,f)))))");
    check("withsol('sol1',comp1.ht.T)", "call(withsol,'sol1',.(.(comp1,ht),T))");
    check("f(r.1..n)", "call(f,..(.(r,1),n))");
    check("cos({0 pi/4 pi/2})", "call(cos,array(0,/(pi,4),/(pi,2)))");
    check("{{1,2},{3,4}}[W/(m*K)]", "[W/(m*K)](array(array(1,2),array(3,4)))");
    check("∇ · q + Aᵀ:B", "+(∇ ·(q),:(ᵀ(A),B))");
    check("a × b · c", "·(×(a,b),c)");
    check("range(0,.2,1) 2, 1.E-2[µm]", "list(call(range,0,.2,1),2,[µm](1.E-2))", Input::List);
    check("if(x>=0,f(),-x)", "call(if,>=(x,0),call(f),-(x))");
    auto reject = [&](std::string_view expr, std::size_t offset) {
        auto result = parse(expr);
        const auto* error = std::get_if<Diagnostic>(&result);
        if (!error || error->span.begin != offset || error->span.end > expr.size()) {
            std::cerr << "Bad diagnostic for " << expr << '\n';
            ++errors;
        }
    };
    reject("", 0);
    reject("a +", 3);
    reject("1e-", 0);
    reject("1.2.3", 3);
    reject("x..n", 1);
    reject("x.1e3", 2);
    reject("a[", 1);
    reject("a[ ]", 1);
    reject("a[kg[m]]", 4);
    reject("f(1 2)", 4);
    reject("(x", 2);
    reject("1 2", 2);
    reject("x @ y", 2);
    reject("{1,}", 3);
    reject("'unclosed", 0);
    reject(std::string(2000, '('), 129);
    return errors ? 1 : 0;
}
