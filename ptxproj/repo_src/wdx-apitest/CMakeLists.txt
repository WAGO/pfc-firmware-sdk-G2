cmake_minimum_required(VERSION 3.24)

# determine cmake project version from VERSION file
file(STRINGS "VERSION" PROJECT_VERSION_FROM_FILE)
if(PROJECT_VERSION_FROM_FILE MATCHES "^([0-9]+)\\.([0-9]+)\\.([0-9]+)([+-](.+))?$")
    set(PROJECT_VERSION_NUMBERS "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}.${CMAKE_MATCH_3}")
    set(PROJECT_VERSION_REVISION "${CMAKE_MATCH_5}")
    set(FULL_PROJECT_VERSION "${PROJECT_VERSION_FROM_FILE}")
else()
    message(FATAL_ERROR "`VERSION` does not match semver format")
endif()

project(wdx-linux-apitest
    VERSION ${PROJECT_VERSION_NUMBERS}
    DESCRIPTION "WDx Linux API test client")

# Default C/C++ options
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# General compile options
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-O0)
else()
    add_compile_options(-DNDEBUG)
endif()

option(WITHOUT_TEST "Disable unit test" OFF)
option(WITH_CPPTEST "Enable Parasoft C/C++test target" OFF)
option(WITH_COVERAGE "Enable code coverage" OFF)
option(FETCH_DEPENDENCIES "Download dependencies locally" OFF)
option(DISABLE_TSR_OUTPUT "Disable TSR output from unit tests" OFF)

find_program(CCACHE_FOUND ccache)
if(CCACHE_FOUND)
    set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE ccache)
endif(CCACHE_FOUND)

# Enable C/C++test target
if(WITH_CPPTEST)
    if(PROJECT_IS_TOP_LEVEL)
        list(APPEND CPPTEST_ADDITIONAL_OPTS "-exclude" "/**/_deps/**")

        include(tools/cmake/CppTestWrapperHelper.cmake)
        # override target specified by library
        add_custom_target(lint DEPENDS cpptest-wagoseicertcpp)
    endif(PROJECT_IS_TOP_LEVEL)
endif(WITH_CPPTEST)

find_package(PkgConfig REQUIRED)

if (NOT(FETCH_DEPENDENCIES))
    pkg_check_modules(WDX_LINUX_CLIENT REQUIRED libwdxlinuxosclient)
    pkg_check_modules(WDX_LINUX_FILE REQUIRED libwdxlinuxosfile)
    pkg_check_modules(WDX_LINUX_COM REQUIRED libwdxlinuxoscom)
    pkg_check_modules(WDX_CORE REQUIRED wdxcore)
    pkg_check_modules(WDX_TEST REQUIRED wdxtest)
    pkg_check_modules(WC_LIB REQUIRED libcommonheader)
    pkg_check_modules(WSTD_LIB wstd)
    pkg_check_modules(WAGO_LOGGING REQUIRED libwagologging)
    pkg_check_modules(WAGO_PRIVILEGES REQUIRED libwagoprivileges)
    pkg_check_modules(WAGO_TRACE REQUIRED libwtrace)
    set(wdxlinuxosclient_libs ${WDX_LINUX_CLIENT_LIBRARIES})
    set(wdxlinuxosfile_libs ${WDX_LINUX_FILE_LIBRARIES})
    set(wdxlinuxoscom_libs ${WDX_LINUX_COM_LIBRARIES})
    set(wdxcore_libs ${WDX_CORE_LIBRARIES})
    set(wdxtest_libs ${WDX_TEST_LIBRARIES})
    set(common_header ${WC_LIB_LIBRARIES})
    set(pfc_wstd ${WSTD_LIB_LIBRARIES})
    set(wago_logging_libs ${WAGO_LOGGING_LIBRARIES})
    set(wago_privileges_libs ${WAGO_PRIVILEGES_LIBRARIES})
    set(wago_trace_libs ${WAGO_TRACE_LIBRARIES})
else()
    # Local development path (the CMake presets enable FETCH_DEPENDENCIES).
    # Set FETCHCONTENT_SOURCE_DIR_WDX-LINUX to a local checkout to build against
    # it instead of fetching from git.
    include(FetchContent)
    FetchContent_Declare(
        wdx-linux
        GIT_REPOSITORY git@svgithub01001.wago.local:BU-Automation/wdx-linux.git
        GIT_TAG        eb8b01d5b17870002fb69d3f60b06d273990113f # 3.0.0
    )
    FetchContent_Declare(
        wdx-core
        GIT_REPOSITORY git@svgithub01001.wago.local:BU-Automation/wdx-core.git
        GIT_TAG        7b7f407cef1e9d646ec897a75f1401471c67bb22 # 2.8.0
    )
    FetchContent_Declare(
        common-header
        GIT_REPOSITORY git@svgithub01001.wago.local:BU-Automation/common-header.git
        GIT_TAG        a9592b62885d3e3cc3ab7873fbb79284dd7df915 # 2.5.0
    )
    FetchContent_Declare(
        pfc-wstd
        GIT_REPOSITORY git@svgithub01001.wago.local:BU-Automation/pfc-wstd.git
        GIT_TAG        102ed06688e001be776140b28f7cf7ba7cbb2738 # 2.12.0
    )
    FetchContent_Declare(
        daemon-utils
        GIT_REPOSITORY git@svgithub01001.wago.local:BU-Automation/daemon-utils.git
        GIT_TAG        59f581b34afe0dce64e1799cbbe1fa8f2a209074 # 2.5.3
    )
    FetchContent_MakeAvailable(wdx-linux wdx-core common-header pfc-wstd daemon-utils)
    set(wdxlinuxosclient_libs wdxlinuxosclient)
    set(wdxlinuxosfile_libs wdxlinuxosfile)
    set(wdxlinuxoscom_libs wdxlinuxoscom)
    set(wdxcore_libs wdxcore)
    set(wdxtest_libs wdxtest)
    set(common_header libcommonheader)
    set(pfc_wstd wstd)
    set(wago_logging_libs wagologging)
    set(wago_privileges_libs wagoprivileges)
    set(wago_trace_libs wtrace)
endif()

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

# apitest client
file(GLOB_RECURSE apitest_sources CONFIGURE_DEPENDS src/apitest/*.cpp)
add_executable(apitest ${apitest_sources})
target_link_libraries(apitest PRIVATE
    ${wdxcore_libs} ${common_header} ${pfc_wstd} ${wdxlinuxosfile_libs} ${wdxlinuxosclient_libs}
)
set_target_properties(apitest PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_include_directories(apitest PRIVATE src/apitest)
install(TARGETS apitest RUNTIME DESTINATION sbin)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/config/apitest/apitest.wdm.json DESTINATION /etc/wdx/wde)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/config/apitest/apitest.wdd.json DESTINATION /etc/wdx/wde)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/config/apitest/0763-1108.wdd.json DESTINATION /etc/wdx/wdd)

if(NOT(WITHOUT_TEST))
    enable_testing()
    find_package(GTest REQUIRED)

    include(GoogleTest)

    # apitest client unit tests: compile the apitest sources including client.cpp
    # (for apitest_client + create_client(), needed to exercise the reconnect
    # fixes) but do NOT link the client library, whose main.cpp would clash with
    # GTest::gtest_main.
    file(GLOB apitest_test_sources CONFIGURE_DEPENDS test-src/common/*.cpp test-src/apitest/*.cpp)
    add_executable(apitest_test ${apitest_test_sources} ${apitest_sources})
    set_target_properties(apitest_test PROPERTIES EXPORT_COMPILE_COMMANDS OFF)
    target_include_directories(apitest_test PRIVATE src/apitest)
    target_link_libraries(apitest_test PRIVATE
        GTest::gtest_main GTest::gmock
        ${wdxtest_libs} ${wdxcore_libs} ${common_header} ${pfc_wstd} ${wdxlinuxosfile_libs} ${wdxlinuxoscom_libs}
        ${wago_trace_libs} ${wago_logging_libs} ${wago_privileges_libs}
        atomic Threads::Threads
    )
    target_compile_definitions(apitest_test PRIVATE
        DISABLE_TSR_OUTPUT=$<IF:$<BOOL:${DISABLE_TSR_OUTPUT}>,true,false>
    )
    gtest_discover_tests(apitest_test XML_OUTPUT_DIR "${CMAKE_BINARY_DIR}/test-results")

    if(PROJECT_IS_TOP_LEVEL)
        add_custom_target(check
            DEPENDS apitest_test COMMAND ${CMAKE_BINARY_DIR}/apitest_test --gtest_output=xml:${CMAKE_BINARY_DIR}/apitest-test-results.xml
        )
    endif(PROJECT_IS_TOP_LEVEL)

    # Run valgrind memcheck on the test executable through CTest.
    # --error-exitcode=1 turns any memory error into a failing test.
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
            NAME memcheck_apitest_test
            COMMAND ${VALGRIND_EXECUTABLE} ${memcheck_valgrind_options} $<TARGET_FILE:apitest_test>
        )
        set_tests_properties(memcheck_apitest_test PROPERTIES LABELS memcheck)

        add_custom_target(memcheck
            COMMAND ${CMAKE_CTEST_COMMAND} -L memcheck --output-on-failure
                    --output-junit ${CMAKE_BINARY_DIR}/memcheck-test-results.xml
            DEPENDS apitest_test
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Running valgrind memcheck on wdx-linux-apitest test executable"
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
        setup_target_for_coverage_gcovr_combined(
            NAME coverage
            EXECUTABLES apitest_test
            EXCLUDE "test-*/*" # do not count test sources towards coverage
        )
    endif()

endif()
