cmake_minimum_required(VERSION 3.24)
project(Core VERSION 0.1.0 LANGUAGES C CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(core INTERFACE)
add_library(core::core ALIAS core)
target_include_directories(core INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

install(TARGETS core EXPORT CoreTargets)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT CoreTargets
    FILE CoreTargets.cmake
    NAMESPACE core::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Core)
configure_package_config_file(
    cmake/CoreConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/CoreConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Core)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/CoreConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/CoreConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/CoreConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Core)

if(BUILD_TESTING)
    include(CTest)
    enable_language(C)
    add_executable(core_abi_layout_probe tests/abi_layout_probe.c)
    target_link_libraries(core_abi_layout_probe PRIVATE core::core)
    set_target_properties(core_abi_layout_probe PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
    target_compile_options(core_abi_layout_probe PRIVATE -Wall -Wextra -Werror -pedantic -UNDEBUG)
    add_test(NAME core_abi_layout_probe COMMAND core_abi_layout_probe)

    add_executable(core_allocator_diagnostic_test tests/allocator_diagnostic_test.c)
    target_link_libraries(core_allocator_diagnostic_test PRIVATE core::core)
    set_target_properties(core_allocator_diagnostic_test PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
    target_compile_options(core_allocator_diagnostic_test PRIVATE -Wall -Wextra -Werror -pedantic -UNDEBUG)
    add_test(NAME core_allocator_diagnostic_test COMMAND core_allocator_diagnostic_test)
endif()
