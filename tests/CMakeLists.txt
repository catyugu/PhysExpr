add_executable(cexpr_tests parser.cpp)
target_link_libraries(cexpr_tests PRIVATE cexpr::cexpr cexpr_options)
cexpr_stage_runtime(cexpr_tests)
add_test(NAME cexpr.parser COMMAND cexpr_tests)
