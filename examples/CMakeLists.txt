# 示例可执行：只依赖库的公开接口
add_executable(physexpr_example main.cpp)

target_link_libraries(physexpr_example
    PRIVATE
    physexpr::physexpr
    physexpr_options
)

physexpr_stage_runtime(physexpr_example)
