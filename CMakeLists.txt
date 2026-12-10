cmake_minimum_required(VERSION 3.21)
project(QuirewiseTypes VERSION 0.1.1 LANGUAGES C)

# Quirewise types: the shared vocabulary (status taxonomy, format ids, page
# contract, runtime buffer). No dependencies; every other package depends on
# this one.

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CTest)

option(QUIREWISE_TYPES_BUILD_SHARED "Build as a shared library" OFF)
option(QUIREWISE_TYPES_BUILD_TOOL "Reserved; no tool in this package" OFF)

if(QUIREWISE_TYPES_BUILD_SHARED)
    set(QW_LIBRARY_TYPE SHARED)
else()
    set(QW_LIBRARY_TYPE STATIC)
endif()

add_library(quirewise_types ${QW_LIBRARY_TYPE} src/status.c src/runtime.c)
add_library(Quirewise::Types ALIAS quirewise_types)
set_target_properties(quirewise_types PROPERTIES
    EXPORT_NAME Types
    OUTPUT_NAME quirewise_types
    POSITION_INDEPENDENT_CODE ON
    C_STANDARD 11
    C_STANDARD_REQUIRED ON)
target_compile_features(quirewise_types PUBLIC c_std_11)
target_include_directories(quirewise_types
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
if(MSVC)
    target_compile_options(quirewise_types PRIVATE /W4)
else()
    target_compile_options(quirewise_types PRIVATE -Wall -Wextra -Wpedantic
        -Wshadow -Wstrict-prototypes -Wmissing-prototypes)
endif()

install(TARGETS quirewise_types EXPORT QuirewiseTypesTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT QuirewiseTypesTargets
    NAMESPACE Quirewise::
    FILE QuirewiseTypesTargets.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseTypes)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/QuirewiseTypesConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseTypesConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseTypes)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseTypesConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseTypesConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseTypesConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseTypes)

if(BUILD_TESTING)
    function(qw_types_test name source)
        add_executable(${name} ${source})
        target_compile_features(${name} PRIVATE c_std_11)
        target_link_libraries(${name} PRIVATE Quirewise::Types)
        add_test(NAME ${name} COMMAND ${name})
    endfunction()

    qw_types_test(quirewise_types_status_test tests/status_test.c)
    qw_types_test(quirewise_types_runtime_test tests/runtime_test.c)
endif()