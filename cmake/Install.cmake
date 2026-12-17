include(CMakePackageConfigHelpers)

set(package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/physexpr")

install(TARGETS physexpr EXPORT physexprTargets)
install(DIRECTORY "${PROJECT_SOURCE_DIR}/include/"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
install(FILES "${PROJECT_SOURCE_DIR}/LICENSE"
    DESTINATION "${CMAKE_INSTALL_DOCDIR}")
install(EXPORT physexprTargets
    NAMESPACE physexpr::
    DESTINATION "${package_dir}")

configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/cmake/physexprConfig.cmake.in"
    "${PROJECT_BINARY_DIR}/physexprConfig.cmake"
    INSTALL_DESTINATION "${package_dir}")
write_basic_package_version_file(
    "${PROJECT_BINARY_DIR}/physexprConfigVersion.cmake"
    VERSION "${PHYSEXPR_VERSION}"
    COMPATIBILITY "${PHYSEXPR_VERSION_COMPATIBILITY}")
install(FILES
    "${PROJECT_BINARY_DIR}/physexprConfig.cmake"
    "${PROJECT_BINARY_DIR}/physexprConfigVersion.cmake"
    DESTINATION "${package_dir}")
