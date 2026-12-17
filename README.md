# PhysExpr

独立的 C++20 工程表达式库，目标语言为 COMSOL 6.4 表达式。当前完成 P0 和 P1，可解析并检查语法、查看 AST 和错误位置。单位内容、量纲、类型和数学求值尚未实现。

[实施计划](docs/plan.md) · [语法与兼容性](docs/language.md) · [测试与性能验收](docs/validation.md)

## 构建

需要 CMake 3.22+ 和支持 C++20 的编译器。库与测试均可离线构建。静态库和共享库使用独立目录。

```sh
cmake -S . -B build -DBUILD_SHARED_LIBS=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
cmake --install build --config Release --prefix ./_install
```

共享库改用 `-B build-shared -DBUILD_SHARED_LIBS=ON`，后续命令相应更换目录。示例程序 `physexpr_example` 接收一个带引号的表达式，按节点生成顺序打印源文本。多配置生成器需在 examples 下对应配置目录查找。

独立构建默认开启 PHYSEXPR_BUILD_TESTS、PHYSEXPR_BUILD_EXAMPLES、PHYSEXPR_WERROR、PHYSEXPR_INSTALL，嵌入时默认关闭。可用 `add_subdirectory(physexpr)` 嵌入源码，或设置 CMAKE_PREFIX_PATH 指向安装前缀后使用 `find_package(physexpr CONFIG REQUIRED)`。两者都通过 `target_link_libraries(app PRIVATE physexpr::physexpr)` 链接。Windows 源码嵌入可调用 `physexpr_stage_runtime(app)` 复制 DLL。

## 解析

```cpp
#include <physexpr/syntax.hpp>
#include <iostream>

int main() {
    auto result = physexpr::parse("1/2[m]");
    if (auto* error = std::get_if<physexpr::Diagnostic>(&result)) {
        std::cerr << error->span.begin << " " << error->message;
        return 1;
    }
    const auto& tree = std::get<physexpr::Tree>(result);
    std::cout << tree.text(tree.nodes.back().token); // /
}
```

解析接口在 1.0 前可能调整。使用相同工具链和兼容的 C++ 运行库链接共享库。CI 仅处理 main 的 push 和目标为 main 的 PR。本地复现可运行 `python .github/scripts/check_build.py --scope all --linkage shared`。
