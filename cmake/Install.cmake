include(CMakePackageConfigHelpers)

set(package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/cexpr")

install(TARGETS cexpr EXPORT cexprTargets)
install(DIRECTORY "${PROJECT_SOURCE_DIR}/include/"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
install(FILES "${PROJECT_SOURCE_DIR}/LICENSE"
    DESTINATION "${CMAKE_INSTALL_DOCDIR}")
install(EXPORT cexprTargets
    NAMESPACE cexpr::
    DESTINATION "${package_dir}")

configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/cmake/cexprConfig.cmake.in"
    "${PROJECT_BINARY_DIR}/cexprConfig.cmake"
    INSTALL_DESTINATION "${package_dir}")
write_basic_package_version_file(
    "${PROJECT_BINARY_DIR}/cexprConfigVersion.cmake"
    VERSION "${CEXPR_VERSION}"
    COMPATIBILITY "${CEXPR_VERSION_COMPATIBILITY}")
install(FILES
    "${PROJECT_BINARY_DIR}/cexprConfig.cmake"
    "${PROJECT_BINARY_DIR}/cexprConfigVersion.cmake"
    DESTINATION "${package_dir}")
