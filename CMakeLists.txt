cmake_minimum_required(VERSION 3.14)

project(ctools
    VERSION 0.26.11
    DESCRIPTION "Lightweight C++17 utility library for terminal control and daily math"
    HOMEPAGE_URL "https://github.com/CMei111/ctools"
    LANGUAGES CXX
)

add_library(ctools INTERFACE)
add_library(ctools::ctools ALIAS ctools)

target_compile_features(ctools INTERFACE cxx_std_17)

target_include_directories(ctools INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

#if(WIN32)
#    target_link_libraries(ctools INTERFACE
#        # crypt32
#    )
#endif()

include(GNUInstallDirs)
install(TARGETS ctools EXPORT ctoolsTargets)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.hpp"
)

install(EXPORT ctoolsTargets
    FILE ctoolsTargets.cmake
    NAMESPACE ctools::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ctools
)

include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/ctoolsConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ctoolsConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/ctoolsConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ctools
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/ctoolsConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/ctoolsConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ctools
)