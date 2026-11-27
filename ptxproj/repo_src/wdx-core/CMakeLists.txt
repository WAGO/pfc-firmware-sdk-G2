cmake_minimum_required(VERSION 3.25)

# determine cmake project version from VERSION file
file(STRINGS "VERSION" PROJECT_VERSION_FROM_FILE)
if(PROJECT_VERSION_FROM_FILE MATCHES "^([0-9]+)\\.([0-9]+)\\.([0-9]+)([-+](.+))?$")
    set(PROJECT_VERSION_NUMBERS "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}.${CMAKE_MATCH_3}")
    set(PROJECT_VERSION_REVISION "${CMAKE_MATCH_5}")
    set(FULL_PROJECT_VERSION "${PROJECT_VERSION_FROM_FILE}")
else()
    message(ERROR "`VERSION` does not match semver format")
endif()

project(wdx-core
    VERSION ${PROJECT_VERSION_NUMBERS}
    DESCRIPTION "WDx Core")

# Default C++ options
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT DEFINED CMAKE_POSITION_INDEPENDENT_CODE)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

# General compile options
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-O0)
else()
    add_compile_options(-DNDEBUG)
endif()

option(WITHOUT_TEST "Disable unit test" OFF)
option(WITHOUT_TEST_LIB "Disable build of testing library" OFF)
option(WITH_CPPTEST "Enable Parasoft C/C++test target" OFF)
option(WITH_COVERAGE "Enable code coverage" OFF)
option(WITH_CLANG_TIDY "Enable clang-tidy analysis during C++ builds" OFF)
option(FETCH_DEPENDENCIES "Download dependencies locally" OFF)
option(WDA_DISABLE_AUTH "Turn off the need for authentication on the REST-API" OFF)
option(ADMIN_WITH_ALL_PERMISSIONS "admin user has all permissions" OFF)
option(WDA_PARAMETER_PROVIDER "Build libwdxwda with included parameter provider for WDA's own settings" ON)
option(DISABLE_TSR_OUTPUT "Disable TSR output from unit tests" OFF)

find_program(CCACHE_FOUND ccache)
if(CCACHE_FOUND)
    set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE ccache)
endif(CCACHE_FOUND)

if(WITH_CLANG_TIDY)
    find_program(CLANG_TIDY_EXECUTABLE NAMES clang-tidy clang-tidy-20)
    if(NOT CLANG_TIDY_EXECUTABLE)
        message(FATAL_ERROR "clang-tidy not found")
    endif()

    set(CLANG_TIDY_HEADER_FILTER "^${CMAKE_SOURCE_DIR}/(src|inc)/")
    set(CMAKE_CXX_CLANG_TIDY
        ${CLANG_TIDY_EXECUTABLE}
        "--header-filter=${CLANG_TIDY_HEADER_FILTER}")
endif()

# Enable C/C++test target
if(WITH_CPPTEST)
    if(PROJECT_IS_TOP_LEVEL)
        list(APPEND CPPTEST_ADDITIONAL_OPTS "-exclude" "/**/_deps/**")

        include(tools/cmake/CppTestWrapperHelper.cmake)
        # override target specified by library
        add_custom_target(lint DEPENDS cpptest-wagoseicertcpp) # Run only a subset of all possible analysis rules, taken from `cmake-run-cpptests.bbclass`.
    endif(PROJECT_IS_TOP_LEVEL)
endif(WITH_CPPTEST)

find_package(PkgConfig)
find_package(nlohmann_json REQUIRED)
set(WSTD_DEPLOY_CPP20 OFF)
set(WSTD_ENABLE_SYSTEM_DEPS OFF)
set(WSTD_ENABLE_POSIX_DEPS OFF)
if (NOT(FETCH_DEPENDENCIES))
    pkg_check_modules(WC_LIB libcommonheader) # populates WC_LIB_LIBRARIES
    pkg_check_modules(WSTD_LIB wstd) # populates WSTD_LIB_LIBRARIES
    set(common_header ${WC_LIB_LIBRARIES})
    set(pfc_wstd ${WSTD_LIB_LIBRARIES})
else()
    include(FetchContent)
    FetchContent_Declare(
        common-header
        GIT_REPOSITORY git@svgithub01001.wago.local:BU-Automation/common-header.git
        GIT_TAG        26e529535ba06d337519400053592173cb144ecb # 2.6.0
    )
    FetchContent_Declare(
        pfc-wstd
        GIT_REPOSITORY git@svgithub01001.wago.local:BU-Automation/pfc-wstd.git
        GIT_TAG        102ed06688e001be776140b28f7cf7ba7cbb2738 # 2.12.0
    )
    FetchContent_MakeAvailable(common-header pfc-wstd)
    set(common_header libcommonheader)
    set(pfc_wstd wstd)
endif()

# libwdxcore: static library, single header, .pc-file
set(core_lib_target wdxcore)
set(core_lib_description "WDx Core library.")
file(GLOB_RECURSE sources src/libwdxcore/**/*.cpp src/libwdxcore/*.cpp)
add_library(${core_lib_target} STATIC ${sources})
set(core_pc_req_public "${core_pc_req_public} wstd libcommonheader")
set_target_properties(${core_lib_target} PROPERTIES
    EXPORT_COMPILE_COMMANDS ON
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
target_link_libraries(${core_lib_target} PRIVATE
    ${common_header} ${pfc_wstd}
    atomic nlohmann_json::nlohmann_json
)
target_include_directories(${core_lib_target} PUBLIC inc)
target_include_directories(${core_lib_target} PRIVATE src/libwdxcore)
target_compile_definitions(${core_lib_target} PRIVATE 
    ADMIN_WITH_ALL_PERMISSIONS=$<IF:$<BOOL:${ADMIN_WITH_ALL_PERMISSIONS}>,true,false>
)
install(TARGETS ${core_lib_target} ARCHIVE DESTINATION lib)
file(GLOB core_lib_headers
     RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
     inc/wago/wdx/*.hpp
)
install(FILES ${core_lib_headers} DESTINATION include/wago/wdx)
install(DIRECTORY inc/wago/wdx/wdmm DESTINATION include/wago/wdx)
install(DIRECTORY inc/wago/wdx/file_transfer DESTINATION include/wago/wdx)
configure_file(${core_lib_target}.pc.in ${core_lib_target}.pc @ONLY) 
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${core_lib_target}.pc
    DESTINATION lib/pkgconfig)

# libwdxwda: static library, .pc-file
set(IMPLEMENTED_WDA_REST_API_VERSION 1.11.0)
set(wda_lib_target wdxwda)
set(wda_lib_description "Implementation of WDA REST-API including File-API.")
file(GLOB_RECURSE sources src/libwdxwda/**/*.cpp src/libwdxwda/*.cpp)
add_library(${wda_lib_target} STATIC ${sources})
set(wda_pc_req_public "${wda_pc_req_public} libcommonheader")
set_target_properties(${wda_lib_target} PROPERTIES
    EXPORT_COMPILE_COMMANDS ON
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
set(wda_pc_req_public "${wda_pc_req_public} wdxcore")
target_link_libraries(${wda_lib_target} PRIVATE
    ${core_lib_target} ${common_header} ${pfc_wstd}
    nlohmann_json::nlohmann_json
)
target_include_directories(${wda_lib_target} PUBLIC inc)
target_include_directories(${wda_lib_target} PRIVATE src/libwdxcore)
target_include_directories(${wda_lib_target} PRIVATE src/libwdxwda)
target_compile_definitions(${wda_lib_target} PRIVATE 
    WDXWDA_API=WC_API_EXPORT
    REST_API_VERSION=\"${IMPLEMENTED_WDA_REST_API_VERSION}\"
    WDXWDA_VERSION=${FULL_PROJECT_VERSION}
    WDXWDA_MAJOR=${PROJECT_VERSION_MAJOR}
    WDXWDA_MINOR=${PROJECT_VERSION_MINOR}
    WDXWDA_BUGFIX=${PROJECT_VERSION_PATCH}
    WDXWDA_REVISION=${PROJECT_VERSION_REVISION}
    ALLOW_HTTP=false
    DISABLE_AUTH=$<IF:$<BOOL:${WDA_DISABLE_AUTH}>,true,false>
    PARAMETER_PROVIDER=$<IF:$<BOOL:${WDA_PARAMETER_PROVIDER}>,true,false>
)
install(TARGETS ${wda_lib_target} ARCHIVE DESTINATION lib)
install(DIRECTORY inc/wago/wdx/wda DESTINATION include/wago/wdx)
configure_file(${wda_lib_target}.pc.in ${wda_lib_target}.pc @ONLY) 
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${wda_lib_target}.pc
    DESTINATION lib/pkgconfig)

# libwdxtest: static library
if(NOT WITHOUT_TEST_LIB)
    find_package(GTest REQUIRED)
    set(test_lib_target wdxtest)
    set(test_lib_description "Library which provides utilities for testing WDx components, such as providers.")
    file(GLOB_RECURSE sources src/libwdxtest/**/*.cpp src/libwdxtest/*.cpp)
    add_library(${test_lib_target} STATIC ${sources})
    set(test_pc_req_public "${test_pc_req_public} wstd libcommonheader")
    set_target_properties(${test_lib_target} PROPERTIES
        EXPORT_COMPILE_COMMANDS OFF
        VERSION ${PROJECT_VERSION})
    set(test_pc_req_public "${test_pc_req_public} wdxcore") # Avoid 'GTest'
    target_link_libraries(${test_lib_target} PRIVATE
        ${core_lib_target} ${common_header} ${pfc_wstd}
        nlohmann_json::nlohmann_json GTest::GTest
    )
    target_include_directories(${test_lib_target} PUBLIC inc)
    target_include_directories(${test_lib_target} PRIVATE src/libwdxtest)
    target_compile_options(${test_lib_target} PRIVATE -O0)
    install(TARGETS ${test_lib_target} ARCHIVE DESTINATION lib)
    install(DIRECTORY inc/wago/wdx/test DESTINATION include/wago/wdx)
    configure_file(${test_lib_target}.pc.in ${test_lib_target}.pc @ONLY)
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${test_lib_target}.pc
        DESTINATION lib/pkgconfig)
endif(NOT WITHOUT_TEST_LIB)

if(NOT(WITHOUT_TEST))
    enable_testing()
    file(GLOB_RECURSE test_sources test-src/**/*.cpp)
    add_executable(${PROJECT_NAME}_test ${test_sources})
    set_target_properties(${PROJECT_NAME}_test PROPERTIES EXPORT_COMPILE_COMMANDS OFF)
    if(WITH_CLANG_TIDY)
        # Keep clang-tidy on production code, but skip dedicated test sources.
        set_target_properties(${PROJECT_NAME}_test PROPERTIES CXX_CLANG_TIDY "")
    endif()
    if(WITHOUT_TEST_LIB)
        message(WARNING "WITHOUT_TEST_LIB is enabled while unit tests are enabled; ${test_lib_target} will not be linked to ${PROJECT_NAME}_test")
    endif()
    target_link_libraries(${PROJECT_NAME}_test
        GTest::gtest_main GTest::gmock
        ${core_lib_target} ${wda_lib_target} ${common_header} ${pfc_wstd}
        nlohmann_json::nlohmann_json
    )
    if(NOT WITHOUT_TEST_LIB)
        target_link_libraries(${PROJECT_NAME}_test ${test_lib_target})
    endif()
    include(GoogleTest)
    gtest_discover_tests(${PROJECT_NAME}_test XML_OUTPUT_DIR "${CMAKE_BINARY_DIR}/test-results.xml")
    target_include_directories(${PROJECT_NAME}_test PRIVATE inc)
    target_include_directories(${PROJECT_NAME}_test PRIVATE src/libwdxcore src/libwdxwda)
    if(NOT WITHOUT_TEST_LIB)
        target_include_directories(${PROJECT_NAME}_test PRIVATE src/libwdxtest)
    endif()
    target_include_directories(${PROJECT_NAME}_test PRIVATE test-inc)
    # Force-include GoogleTest ADL print hooks so every test TU sees them and
    # the raw-byte printer is not selected for wdx value/response types.
    target_compile_options(${PROJECT_NAME}_test PRIVATE
        -include common/gtest_print_helpers.hpp)
    target_compile_definitions(${PROJECT_NAME}_test PRIVATE 
        REST_API_VERSION=\"${IMPLEMENTED_WDA_REST_API_VERSION}\"
        DISABLE_TSR_OUTPUT=$<IF:$<BOOL:${DISABLE_TSR_OUTPUT}>,true,false>
    )
    if(PROJECT_IS_TOP_LEVEL)
        add_custom_target(check DEPENDS ${PROJECT_NAME}_test COMMAND ${CMAKE_BINARY_DIR}/${PROJECT_NAME}_test --gtest_output=xml:${CMAKE_BINARY_DIR}/test-results.xml)
    endif(PROJECT_IS_TOP_LEVEL)

    # Run valgrind memcheck on the test executable through CTest. The test binary
    # is registered as a valgrind-wrapped test carrying the "memcheck" label; the
    # custom target below runs it with CTest and writes JUnit results consumed by
    # the Jenkins unit-test stage. --error-exitcode=1 turns any memory error into
    # a failing test.
    find_program(VALGRIND_EXECUTABLE valgrind)
    if(PROJECT_IS_TOP_LEVEL AND VALGRIND_EXECUTABLE)
        set(memcheck_valgrind_options
            --tool=memcheck
            --leak-check=full
            --track-origins=yes
            --fullpath-after=
            --sigill-diagnostics=no
            --demangle=yes
            --num-callers=30
            --sim-hints=no-nptl-pthread-stackcache
            --error-exitcode=1
        )

        add_test(
            NAME memcheck_${PROJECT_NAME}_test
            COMMAND ${VALGRIND_EXECUTABLE} ${memcheck_valgrind_options} $<TARGET_FILE:${PROJECT_NAME}_test>
        )
        set_tests_properties(memcheck_${PROJECT_NAME}_test PROPERTIES LABELS memcheck)

        add_custom_target(memcheck
            COMMAND ${CMAKE_CTEST_COMMAND} -L memcheck --output-on-failure
                    --output-junit ${CMAKE_BINARY_DIR}/memcheck-test-results.xml
            DEPENDS ${PROJECT_NAME}_test
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Running valgrind memcheck on the wdx-core test executable"
            USES_TERMINAL
            VERBATIM
        )
    elseif(NOT VALGRIND_EXECUTABLE)
        message(WARNING "valgrind not found, memcheck target will not be available")
    endif()

    if(WITH_COVERAGE AND PROJECT_IS_TOP_LEVEL)
        list(APPEND CMAKE_PREFIX_PATH "cmake")
        find_package(CodeCoverage)
        # Enable GCC code coverage
        append_coverage_compiler_flags()
        # Define target `coverage`.
        if(PROJECT_IS_TOP_LEVEL)
            setup_target_for_coverage_gcovr(
                NAME coverage
                EXECUTABLE ${PROJECT_NAME}_test
                EXCLUDE "test-*/*" # do not count test sources towards coverage
            )
        endif()
    endif()

endif()
