# 示例可执行：只依赖库的公开接口
add_executable(cexpr_example main.cpp)

target_link_libraries(cexpr_example
    PRIVATE
    cexpr::cexpr
    cexpr_options
)

cexpr_stage_runtime(cexpr_example)
