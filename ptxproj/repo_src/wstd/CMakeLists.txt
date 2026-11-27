cmake_minimum_required (VERSION 3.23)

project(pfc-wstd
    VERSION 2.12.0
    DESCRIPTION "WAGO Standard Library - A collection of utility functions and classes"
)

# Project options
option(BUILD_TESTING "Build tests" ON)
option(BUILD_DOCUMENTATION "Build documentation" OFF)

# Include modular CMake files
include(cmake/CompilerSettings.cmake)

option(WSTD_DEPLOY_CPP20 "Enable features targeting c++20 and above" ON)

add_subdirectory(src)
add_subdirectory(test)

# Installation configuration
install(TARGETS wstd
    FILE_SET HEADERS
)
configure_file(wstd.pc.in wstd.pc @ONLY) 
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/wstd.pc DESTINATION lib/pkgconfig)
install(FILES LICENSE DESTINATION share/licenses/oss)

if(PROJECT_IS_TOP_LEVEL)
    # Include additional configuration modules
    include(cmake/Documentation.cmake)
    include(cmake/Packaging.cmake)
    include(cmake/cpptest.cmake)
endif(PROJECT_IS_TOP_LEVEL)
