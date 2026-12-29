cmake_minimum_required(VERSION 3.16)

include(GNUInstallDirs)

set( HEADER_FILES inc/clap.hpp )

add_library(clap INTERFACE)
set_target_properties(clap PROPERTIES PUBLIC_HEADER "${HEADER_FILES}")
target_include_directories(clap INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

include(CMakePackageConfigHelpers)

install(TARGETS clap
        EXPORT clapTargets
        PUBLIC_HEADER
          DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/
)

set(clap_INSTALL_CMAKEDIR
    ${CMAKE_INSTALL_LIBDIR}/cmake/clap
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/clapConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/clapConfig.cmake
    INSTALL_DESTINATION ${clap_INSTALL_CMAKEDIR}
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/clapConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    EXPORT clapTargets
    FILE clapTargets.cmake
    NAMESPACE clap::
    DESTINATION ${clap_INSTALL_CMAKEDIR}
)
install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/clapConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/clapConfigVersion.cmake
    DESTINATION ${clap_INSTALL_CMAKEDIR}
)
