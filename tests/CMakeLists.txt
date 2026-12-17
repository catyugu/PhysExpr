add_executable(physexpr_tests parser.cpp)
target_link_libraries(physexpr_tests PRIVATE physexpr::physexpr physexpr_options)
physexpr_stage_runtime(physexpr_tests)
add_test(NAME physexpr.parser COMMAND physexpr_tests)
