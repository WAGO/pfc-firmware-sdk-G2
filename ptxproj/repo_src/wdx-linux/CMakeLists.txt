cmake_minimum_required(VERSION 3.24)

# determine cmake project version from VERSION file
file(STRINGS "VERSION" PROJECT_VERSION_FROM_FILE)
if(PROJECT_VERSION_FROM_FILE MATCHES "^([0-9]+)\\.([0-9]+)\\.([0-9]+)([+-](.+))?$")
    set(PROJECT_VERSION_NUMBERS "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}.${CMAKE_MATCH_3}") 
    set(PROJECT_VERSION_REVISION "${CMAKE_MATCH_5}")
    set(FULL_PROJECT_VERSION "${PROJECT_VERSION_FROM_FILE}") 
else()
    message(ERROR "`VERSION` does not match semver format")
endif()

project(wdx-linux
    VERSION ${PROJECT_VERSION_NUMBERS}
    DESCRIPTION "WDx Linux")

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
option(BUILD_DOC "Build documentation" OFF)
option(WITH_SYSTEMD_INTEGRATION "Build paramd with systemd integration" OFF)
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
        add_custom_target(lint DEPENDS cpptest-wagoseicertcpp) # Run only a subset of all possible analysis rules, taken from `cmake-run-cpptests.bbclass`.
    endif(PROJECT_IS_TOP_LEVEL)
endif(WITH_CPPTEST)

find_package(nlohmann_json REQUIRED)
find_package(Boost COMPONENTS system)
if (NOT BOOST_FOUND)
    message("Boost was not found. Assuming libboost_system is installed.")
    set(boost_asio boost_system)
endif()
find_package(CURL REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(FCGI REQUIRED fcgi)
if(WITH_SYSTEMD_INTEGRATION)
    pkg_check_modules(SYSTEMD REQUIRED libsystemd)
    set(systemd_libs ${SYSTEMD_LIBRARIES})
endif()
set(fcgi_libs ${FCGI_LIBRARIES})

if (NOT(FETCH_DEPENDENCIES))
    pkg_check_modules(WDX_CORE REQUIRED wdxcore)
    pkg_check_modules(WDX_WDA REQUIRED wdxwda)
    pkg_check_modules(WDX_TEST REQUIRED wdxtest)
    pkg_check_modules(WC_LIB REQUIRED libcommonheader) # populates WC_LIB_LIBRARIES
    pkg_check_modules(WSTD_LIB wstd) # populates WSTD_LIB_LIBRARIES
    pkg_check_modules(WAGO_LOGGING REQUIRED libwagologging)
    pkg_check_modules(WAGO_OPTPARSING REQUIRED libwagooptparsing)
    pkg_check_modules(WAGO_PRIVILEGES REQUIRED libwagoprivileges)
    pkg_check_modules(WAGO_CRYPTO REQUIRED libwagocrypto)
    pkg_check_modules(WAGO_TRACE REQUIRED libwtrace)
    set(wdxcore_libs ${WDX_CORE_LIBRARIES})
    set(wdxwda_libs ${WDX_WDA_LIBRARIES})
    set(wdxtest_libs ${WDX_TEST_LIBRARIES})
    set(common_header ${WC_LIB_LIBRARIES})
    set(wago_logging_libs ${WAGO_LOGGING_LIBRARIES})
    set(wago_optparsing_libs ${WAGO_OPTPARSING_LIBRARIES})
    set(wago_privileges_libs ${WAGO_PRIVILEGES_LIBRARIES})
    set(wago_crypto_libs ${WAGO_CRYPTO_LIBRARIES})
    set(wago_trace_libs ${WAGO_TRACE_LIBRARIES})

else()
    include(FetchContent)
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
    FetchContent_MakeAvailable(wdx-core common-header pfc-wstd daemon-utils)
    set(common_header libcommonheader)
    set(pfc_wstd wstd)
    set(wdxcore_libs wdxcore)
    set(wdxwda_libs wdxwda)
    set(wdxtest_libs wdxtest)
    set(wago_logging_libs wagologging)
    set(wago_optparsing_libs wagooptparsing)
    set(wago_privileges_libs wagoprivileges)
    set(wago_trace_libs wtrace)
    set(wago_crypto_libs wagocrypto)
endif()

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

# Common utilities: object library (shared by all libraries)
set(common_obj_target wdxlinuxcommon_obj)
file(GLOB_RECURSE common_sources src/common/**/*.cpp src/common/*.cpp)
add_library(${common_obj_target} OBJECT ${common_sources})
target_link_libraries(${common_obj_target} PRIVATE
    ${common_header} ${wdxcore_libs} ${pfc_wstd} ${wago_privileges_libs}
)
if(WITH_SYSTEMD_INTEGRATION)
    target_link_libraries(${common_obj_target} PRIVATE ${systemd_libs})
    target_compile_definitions(${common_obj_target} PRIVATE 
        SYSTEMD_INTEGRATION=true
    )
endif()
set_target_properties(${common_obj_target} PROPERTIES 
    EXPORT_COMPILE_COMMANDS ON
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)
# Export device_file_utils symbols via libwdxlinuxoscom (cpp resides here for singleton visibility)
target_compile_definitions(${common_obj_target} PRIVATE 
    WDXLINUXOSCOM_API=WC_API_EXPORT
)
target_include_directories(${common_obj_target} PUBLIC inc)
target_include_directories(${common_obj_target} PRIVATE src/common)

# libwdxlinuxoscom: object library (for shared compilation of sources)
set(wdxlinuxoscom_obj_target wdxlinuxoscom_obj)
file(GLOB_RECURSE sources src/libwdxlinuxoscom/**/*.cpp src/libwdxlinuxoscom/*.cpp)
add_library(${wdxlinuxoscom_obj_target} OBJECT ${sources})
set(wdxlinuxoscom_pc_req_public "${wdxlinuxoscom_pc_req_public} wdxcore")
target_link_libraries(${wdxlinuxoscom_obj_target} PRIVATE
    ${wdxcore_libs} ${pfc_wstd} ${wago_trace_libs} ${common_header} ${common_obj_target}
    ${boost_asio} atomic nlohmann_json::nlohmann_json
)
if(WITH_SYSTEMD_INTEGRATION)
    target_link_libraries(${wdxlinuxoscom_obj_target} PRIVATE ${systemd_libs})
    target_compile_definitions(${wdxlinuxoscom_obj_target} PRIVATE 
        SYSTEMD_INTEGRATION=true
    )
endif()
set_target_properties(${wdxlinuxoscom_obj_target} PROPERTIES 
    EXPORT_COMPILE_COMMANDS ON
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)
target_compile_definitions(${wdxlinuxoscom_obj_target} PRIVATE 
    WDXLINUXOSCOM_API=WC_API_EXPORT
)
target_include_directories(${wdxlinuxoscom_obj_target} PUBLIC inc)
target_include_directories(${wdxlinuxoscom_obj_target} PRIVATE src/common src/libwdxlinuxoscom)

# libwdxlinuxoscom: shared library (for external use with controlled symbol visibility)
set(wdxlinuxoscom_lib_target wdxlinuxoscom)
set(wdxlinuxoscom_lib_description "Library for interprocess communication for WDx.")
add_library(${wdxlinuxoscom_lib_target} SHARED)
target_link_libraries(${wdxlinuxoscom_lib_target} PRIVATE
    ${wdxcore_libs} ${pfc_wstd} ${wago_trace_libs} ${wago_privileges_libs} ${common_header} ${wdxlinuxoscom_obj_target} ${common_obj_target}
    ${boost_asio} atomic nlohmann_json::nlohmann_json
)
if(WITH_SYSTEMD_INTEGRATION)
    set(wdxlinuxoscom_pc_req_public "${wdxlinuxoscom_pc_req_public} libsystemd")
    target_link_libraries(${wdxlinuxoscom_lib_target} PRIVATE ${systemd_libs})
    target_compile_definitions(${wdxlinuxoscom_lib_target} PRIVATE 
        SYSTEMD_INTEGRATION=true
    )
endif()
set_target_properties(${wdxlinuxoscom_lib_target} PROPERTIES 
    EXPORT_COMPILE_COMMANDS ON
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)
target_include_directories(${wdxlinuxoscom_lib_target} PUBLIC inc)
target_include_directories(${wdxlinuxoscom_lib_target} PRIVATE src/common src/libwdxlinuxoscom)
install(TARGETS ${wdxlinuxoscom_lib_target} LIBRARY DESTINATION lib)
configure_file(lib${wdxlinuxoscom_lib_target}.pc.in lib${wdxlinuxoscom_lib_target}.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/lib${wdxlinuxoscom_lib_target}.pc
    DESTINATION lib/pkgconfig)

# libwdxlinuxosclient: static library
set(wdxlinuxosclient_lib_target wdxlinuxosclient)
set(wdxlinuxosclient_lib_description "Library for easy creation of parameter provider client processes.")
file(GLOB_RECURSE sources src/libwdxlinuxosclient/**/*.cpp src/libwdxlinuxosclient/*.cpp)
add_library(${wdxlinuxosclient_lib_target} STATIC ${sources})
set(wdxlinuxosclient_pc_req_public "${wdxlinuxosclient_pc_req_public} libwdxlinuxoscom libwagooptparsing libwtrace libwagologging libwagoprivileges")
target_link_libraries(${wdxlinuxosclient_lib_target} PRIVATE
    ${wdxcore_libs} ${pfc_wstd} ${wdxlinuxoscom_lib_target} ${wago_optparsing_libs} ${wago_trace_libs} ${wago_logging_libs} ${wago_privileges_libs} ${common_obj_target}
    atomic Threads::Threads
)
if(WITH_SYSTEMD_INTEGRATION)
    target_compile_definitions(${wdxlinuxosclient_lib_target} PRIVATE
        SYSTEMD_INTEGRATION=true
    )
endif()
set_target_properties(${wdxlinuxosclient_lib_target} PROPERTIES
    EXPORT_COMPILE_COMMANDS ON
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
target_include_directories(${wdxlinuxosclient_lib_target} PUBLIC inc)
target_include_directories(${wdxlinuxosclient_lib_target} PRIVATE src/common src/libwdxlinuxosclient)
install(TARGETS ${wdxlinuxosclient_lib_target} ARCHIVE DESTINATION lib)
configure_file(lib${wdxlinuxosclient_lib_target}.pc.in lib${wdxlinuxosclient_lib_target}.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/lib${wdxlinuxosclient_lib_target}.pc
    DESTINATION lib/pkgconfig)

# libwdxlinuxosfile: static library
set(wdxlinuxosfile_lib_target wdxlinuxosfile)
set(wdxlinuxosfile_lib_description "Library which provides utilities for testing parameter service components, such as providers.")
file(GLOB_RECURSE sources src/libwdxlinuxosfile/**/*.cpp src/libwdxlinuxosfile/*.cpp)
add_library(${wdxlinuxosfile_lib_target} STATIC ${sources})
set(wdxlinuxosfile_pc_req_public "${wdxlinuxosfile_pc_req_public} wdxcore libwagoprivileges")
target_link_libraries(${wdxlinuxosfile_lib_target} PRIVATE
    ${wdxcore_libs} ${pfc_wstd} ${wago_privileges_libs} ${common_header} ${common_obj_target}
)
set_target_properties(${wdxlinuxosfile_lib_target} PROPERTIES
    EXPORT_COMPILE_COMMANDS ON
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
target_include_directories(${wdxlinuxosfile_lib_target} PUBLIC inc)
target_include_directories(${wdxlinuxosfile_lib_target} PRIVATE src/common src/libwdxlinuxosfile)
install(TARGETS ${wdxlinuxosfile_lib_target} ARCHIVE DESTINATION lib)
configure_file(lib${wdxlinuxosfile_lib_target}.pc.in lib${wdxlinuxosfile_lib_target}.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/lib${wdxlinuxosfile_lib_target}.pc
    DESTINATION lib/pkgconfig)

# libwdxlinuxosserv: static library
set(wdxlinuxosserv_lib_target wdxlinuxosserv)
set(wdxlinuxosserv_lib_description "Library for creation of parameter service processes.")
file(GLOB_RECURSE sources src/libwdxlinuxosserv/**/*.cpp src/libwdxlinuxosserv/*.cpp)
add_library(${wdxlinuxosserv_lib_target} STATIC ${sources})
set(wdxlinuxosserv_pc_req_public "${wdxlinuxosserv_pc_req_public} wdxcore wdxwda libwdxlinuxoscom libwagoprivileges libwagocrypto fcgi")
target_link_libraries(${wdxlinuxosserv_lib_target} PRIVATE
    ${wdxcore_libs} ${pfc_wstd} ${wdxwda_libs} ${wdxlinuxoscom_lib_target} ${common_header} ${wago_privileges_libs} ${wago_crypto_libs} ${wago_trace_libs} ${common_obj_target}
    ${fcgi_libs} CURL::libcurl nlohmann_json::nlohmann_json
)
if(WITH_SYSTEMD_INTEGRATION)
    set(wdxlinuxosserv_pc_req_public "${wdxlinuxosserv_pc_req_public} libsystemd")
    target_link_libraries(${wdxlinuxosserv_lib_target} PRIVATE ${systemd_libs})
    target_compile_definitions(${wdxlinuxosserv_lib_target} PRIVATE 
        SYSTEMD_INTEGRATION=true
    )
endif()
set_target_properties(${wdxlinuxosserv_lib_target} PROPERTIES
    EXPORT_COMPILE_COMMANDS ON
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
target_compile_definitions(${wdxlinuxosserv_lib_target} PRIVATE 
    WDM_DIR="/etc/wdx/wdm"
    WDD_DIR="/etc/wdx/wdd"
    WDE_DIR="/etc/wdx/wde"
    WDXSERV_VERSION=${FULL_PROJECT_VERSION}
    WDXSERV_MAJOR=${PROJECT_VERSION_MAJOR}
    WDXSERV_MINOR=${PROJECT_VERSION_MINOR}
    WDXSERV_BUGFIX=${PROJECT_VERSION_PATCH}
    WDXSERV_REVISION=${PROJECT_VERSION_REVISION}
)
target_include_directories(${wdxlinuxosserv_lib_target} PUBLIC inc)
target_include_directories(${wdxlinuxosserv_lib_target} PRIVATE src/common src/libwdxlinuxosserv ${FCGI_INCLUDE_DIR}) # include fcgi header
install(TARGETS ${wdxlinuxosserv_lib_target} ARCHIVE DESTINATION lib)
configure_file(lib${wdxlinuxosserv_lib_target}.pc.in lib${wdxlinuxosserv_lib_target}.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/lib${wdxlinuxosserv_lib_target}.pc
    DESTINATION lib/pkgconfig)

# paramd
file(GLOB_RECURSE paramd_sources CONFIGURE_DEPENDS src/paramd/*.cpp
                                                   src/paramd/**/*.cpp)
add_executable(paramd ${paramd_sources})
target_link_libraries(paramd PRIVATE
    ${wdxcore_libs} ${pfc_wstd} ${wdxlinuxosserv_lib_target} ${wdxlinuxoscom_lib_target} ${wago_trace_libs} ${wago_logging_libs} ${wago_privileges_libs} ${wago_optparsing_libs}
    atomic Threads::Threads
)
set_target_properties(paramd PROPERTIES EXPORT_COMPILE_COMMANDS ON)
if(WITH_SYSTEMD_INTEGRATION)
    target_link_libraries(paramd PRIVATE ${systemd_libs})
    target_compile_definitions(paramd PRIVATE 
        SYSTEMD_INTEGRATION=true
        LEGACY_DAEMON=false
    )
endif()
target_include_directories(paramd PRIVATE inc src/common src/paramd)
install(TARGETS paramd RUNTIME DESTINATION sbin)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/config/paramd/paramd.conf DESTINATION /etc/paramd)

# ASIO test server
file(GLOB_RECURSE asio_test_server_sources CONFIGURE_DEPENDS src/asio-testapp/testserver.cpp
                                                             src/common/*.cpp
                                                             src/libwdxlinuxoscom/common/*.cpp
                                                             src/libwdxlinuxoscom/asio/*.cpp
                                                             src/libwdxlinuxoscom/system_abstraction/*.cpp
                                                             src/libwdxlinuxoscom/exception.cpp)
add_executable(asio_test_server ${asio_test_server_sources})
set_target_properties(asio_test_server PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_link_libraries(asio_test_server PRIVATE
    ${wago_privileges_libs} ${wdxcore_libs} ${pfc_wstd} ${common_header}
    ${boost_asio} Threads::Threads
)
target_compile_options(asio_test_server PRIVATE -O0)
target_include_directories(asio_test_server PRIVATE inc src/common src/asio-testapp src/libwdxlinuxoscom)

# ASIO test client
file(GLOB_RECURSE asio_test_client_sources CONFIGURE_DEPENDS src/asio-testapp/testclient.cpp
                                                             src/common/*.cpp
                                                             src/libwdxlinuxoscom/common/*.cpp
                                                             src/libwdxlinuxoscom/asio/*.cpp
                                                             src/libwdxlinuxoscom/system_abstraction/*.cpp
                                                             src/libwdxlinuxoscom/exception.cpp)
add_executable(asio_test_client ${asio_test_client_sources})
set_target_properties(asio_test_client PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_link_libraries(asio_test_client PRIVATE
    ${wago_privileges_libs} ${wdxcore_libs} ${pfc_wstd} ${common_header}
    ${boost_asio} Threads::Threads
)
target_compile_options(asio_test_client PRIVATE -O0)
target_include_directories(asio_test_client PRIVATE inc src/common src/asio-testapp src/libwdxlinuxoscom)

# Example backend client
file(GLOB_RECURSE example_backend_client_sources CONFIGURE_DEPENDS src/examples/clients/backend_client/*.cpp
                                                                   src/examples/providers/*.cpp)
add_executable(example_backend_client ${example_backend_client_sources})
set_target_properties(example_backend_client PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_link_libraries(example_backend_client PRIVATE
    ${wdxlinuxosclient_lib_target} ${wdxcore_libs} ${pfc_wstd} ${wago_logging_libs}
)
target_compile_options(example_backend_client PRIVATE -O0)
target_include_directories(example_backend_client PRIVATE inc src/examples)

# Example file API client
file(GLOB_RECURSE example_file_api_client_sources CONFIGURE_DEPENDS src/examples/clients/file_api_client/*.cpp
                                                                    src/examples/providers/*.cpp)
add_executable(example_file_api_client ${example_file_api_client_sources})
set_target_properties(example_file_api_client PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_link_libraries(example_file_api_client PRIVATE
    ${wdxlinuxosclient_lib_target} ${wdxcore_libs} ${pfc_wstd} ${wago_logging_libs}
)
target_compile_options(example_file_api_client PRIVATE -O0)
target_include_directories(example_file_api_client PRIVATE inc src/examples)

# Example frontend client
file(GLOB_RECURSE example_frontend_client_sources CONFIGURE_DEPENDS src/examples/clients/frontend_client/*.cpp
                                                                    src/examples/providers/*.cpp)
add_executable(example_frontend_client ${example_frontend_client_sources})
set_target_properties(example_frontend_client PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_link_libraries(example_frontend_client PRIVATE
    ${wdxlinuxosclient_lib_target} ${wdxcore_libs} ${pfc_wstd} ${wago_logging_libs}
)
target_compile_options(example_frontend_client PRIVATE -O0)
target_include_directories(example_frontend_client PRIVATE inc src/examples)

# Example homeless provider client
file(GLOB_RECURSE example_homeless_provider_client_sources CONFIGURE_DEPENDS src/examples/clients/homeless_provider_client/*.cpp
                                                                             src/examples/providers/*.cpp)
add_executable(example_homeless_provider_client ${example_homeless_provider_client_sources})
set_target_properties(example_homeless_provider_client PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_link_libraries(example_homeless_provider_client PRIVATE
    ${wdxlinuxosclient_lib_target} ${wdxcore_libs} ${pfc_wstd} ${wago_logging_libs}
)
target_compile_options(example_homeless_provider_client PRIVATE -O0)
target_include_directories(example_homeless_provider_client PRIVATE inc src/examples)

# install all headers
install(DIRECTORY inc/ DESTINATION include)

if(NOT(WITHOUT_TEST))
    enable_testing()
    find_package(GTest REQUIRED)

    include(GoogleTest)

    file(GLOB client_lib_test_sources CONFIGURE_DEPENDS test-src/common/*.cpp test-src/libwdxlinuxosclient/*.cpp)
    add_executable(${wdxlinuxosclient_lib_target}_test ${client_lib_test_sources})
    set_target_properties(${wdxlinuxosclient_lib_target}_test PROPERTIES EXPORT_COMPILE_COMMANDS OFF)
    target_include_directories(${wdxlinuxosclient_lib_target}_test PRIVATE inc test-inc src/common src/libwdxlinuxosclient)
    target_link_libraries(${wdxlinuxosclient_lib_target}_test PRIVATE
        GTest::gtest_main GTest::gmock
        ${wdxtest_libs} ${common_header} ${pfc_wstd} ${wdxlinuxosclient_lib_target} ${wago_trace_libs}
    )
    target_compile_definitions(${wdxlinuxosclient_lib_target}_test PRIVATE 
        DISABLE_TSR_OUTPUT=$<IF:$<BOOL:${DISABLE_TSR_OUTPUT}>,true,false>
    )
    if(WITH_SYSTEMD_INTEGRATION)
        target_compile_definitions(${wdxlinuxosclient_lib_target}_test PRIVATE 
            SYSTEMD_INTEGRATION=true
        )
    endif()
    gtest_discover_tests(${wdxlinuxosclient_lib_target}_test XML_OUTPUT_DIR "${CMAKE_BINARY_DIR}/test-results")

    file(GLOB com_lib_test_sources CONFIGURE_DEPENDS test-src/common/*.cpp test-src/libwdxlinuxoscom/*.cpp)
    add_executable(${wdxlinuxoscom_lib_target}_test ${com_lib_test_sources})
    set_target_properties(${wdxlinuxoscom_lib_target}_test PROPERTIES EXPORT_COMPILE_COMMANDS OFF)
    target_include_directories(${wdxlinuxoscom_lib_target}_test PRIVATE inc test-inc src/common src/libwdxlinuxoscom)
    target_link_libraries(${wdxlinuxoscom_lib_target}_test
        PRIVATE GTest::gtest_main GTest::gmock
        ${boost_asio} ${wdxtest_libs} ${common_header} ${pfc_wstd} ${wdxlinuxoscom_obj_target} ${common_obj_target}
    )
    target_compile_definitions(${wdxlinuxoscom_lib_target}_test PRIVATE 
        DISABLE_TSR_OUTPUT=$<IF:$<BOOL:${DISABLE_TSR_OUTPUT}>,true,false>
    )
    gtest_discover_tests(${wdxlinuxoscom_lib_target}_test XML_OUTPUT_DIR "${CMAKE_BINARY_DIR}/test-results")

    file(GLOB file_lib_test_sources CONFIGURE_DEPENDS test-src/common/*.cpp test-src/libwdxlinuxosfile/*.cpp)
    add_executable(${wdxlinuxosfile_lib_target}_test ${file_lib_test_sources})
    set_target_properties(${wdxlinuxosfile_lib_target}_test PROPERTIES EXPORT_COMPILE_COMMANDS OFF)
    target_include_directories(${wdxlinuxosfile_lib_target}_test PRIVATE inc test-inc src/common src/libwdxlinuxosfile)
    target_link_libraries(${wdxlinuxosfile_lib_target}_test PRIVATE
        GTest::gtest_main GTest::gmock
        ${wdxtest_libs} ${common_header} ${pfc_wstd} ${wdxlinuxosfile_lib_target}
    )
    target_compile_definitions(${wdxlinuxosfile_lib_target}_test PRIVATE 
        DISABLE_TSR_OUTPUT=$<IF:$<BOOL:${DISABLE_TSR_OUTPUT}>,true,false>
    )
    gtest_discover_tests(${wdxlinuxosfile_lib_target}_test XML_OUTPUT_DIR "${CMAKE_BINARY_DIR}/test-results")

    file(GLOB serv_lib_test_sources CONFIGURE_DEPENDS test-src/common/*.cpp test-src/libwdxlinuxosserv/*.cpp test-src/mocks/*.cpp)
    add_executable(${wdxlinuxosserv_lib_target}_test ${serv_lib_test_sources})
    set_target_properties(${wdxlinuxosserv_lib_target}_test PROPERTIES EXPORT_COMPILE_COMMANDS OFF)
    target_include_directories(${wdxlinuxosserv_lib_target}_test PRIVATE inc test-inc src/common src/libwdxlinuxosserv ${FCGI_INCLUDE_DIR})
    target_link_libraries(${wdxlinuxosserv_lib_target}_test PRIVATE
        GTest::gtest_main GTest::gmock
        ${wdxtest_libs} ${common_header} ${pfc_wstd} ${wdxlinuxosserv_lib_target}
    )
    target_compile_definitions(${wdxlinuxosserv_lib_target}_test PRIVATE 
        DISABLE_TSR_OUTPUT=$<IF:$<BOOL:${DISABLE_TSR_OUTPUT}>,true,false>
    )
    if(WITH_SYSTEMD_INTEGRATION)
        target_compile_definitions(${wdxlinuxosserv_lib_target}_test PRIVATE 
            SYSTEMD_INTEGRATION=true
        )
    endif()
    gtest_discover_tests(${wdxlinuxosserv_lib_target}_test XML_OUTPUT_DIR "${CMAKE_BINARY_DIR}/test-results")

    file(GLOB paramd_test_sources CONFIGURE_DEPENDS test-src/common/*.cpp test-src/paramd/*.cpp src/paramd/modules/*.cpp)
    add_executable(paramd_test ${paramd_test_sources})
    set_target_properties(paramd_test PROPERTIES EXPORT_COMPILE_COMMANDS OFF)
    target_include_directories(paramd_test PRIVATE inc test-inc src/common src/paramd)
    target_link_libraries(paramd_test PRIVATE
        GTest::gtest_main GTest::gmock
        ${wdxtest_libs} ${common_header} ${pfc_wstd} ${wdxlinuxosserv_lib_target} ${wago_trace_libs} ${wago_optparsing_libs}
    )
    target_compile_definitions(paramd_test PRIVATE 
        DISABLE_TSR_OUTPUT=$<IF:$<BOOL:${DISABLE_TSR_OUTPUT}>,true,false>
    )
    gtest_discover_tests(paramd_test XML_OUTPUT_DIR "${CMAKE_BINARY_DIR}/test-results")

    if(PROJECT_IS_TOP_LEVEL)
      add_custom_target(check
        #DEPENDS ${PROJECT_NAME}_test
        DEPENDS ${wdxlinuxosclient_lib_target}_test COMMAND ${CMAKE_BINARY_DIR}/${wdxlinuxosclient_lib_target}_test --gtest_output=xml:${CMAKE_BINARY_DIR}/${wdxlinuxosclient_lib_target}-test-results.xml
        DEPENDS ${wdxlinuxoscom_lib_target}_test COMMAND ${CMAKE_BINARY_DIR}/${wdxlinuxoscom_lib_target}_test --gtest_output=xml:${CMAKE_BINARY_DIR}/${wdxlinuxoscom_lib_target}-test-results.xml
        DEPENDS ${wdxlinuxosfile_lib_target}_test COMMAND ${CMAKE_BINARY_DIR}/${wdxlinuxosfile_lib_target}_test --gtest_output=xml:${CMAKE_BINARY_DIR}/${wdxlinuxosfile_lib_target}-test-results.xml
        DEPENDS ${wdxlinuxosserv_lib_target}_test COMMAND ${CMAKE_BINARY_DIR}/${wdxlinuxosserv_lib_target}_test --gtest_output=xml:${CMAKE_BINARY_DIR}/${wdxlinuxosserv_lib_target}-test-results.xml
        DEPENDS ${CMAKE_BINARY_DIR}/paramd_test COMMAND ${CMAKE_BINARY_DIR}/paramd_test --gtest_output=xml:${CMAKE_BINARY_DIR}/paramd-test-results.xml
      )
    endif(PROJECT_IS_TOP_LEVEL)

    # Run valgrind memcheck on the wdx-linux test executables through CTest.
    # Each executable is registered as a valgrind-wrapped test carrying the
    # "memcheck" label; the custom target below runs those tests with CTest and
    # writes JUnit results consumed by the Jenkins unit-test stage.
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

        set(memcheck_test_targets
            ${wdxlinuxosclient_lib_target}_test
            ${wdxlinuxoscom_lib_target}_test
            ${wdxlinuxosfile_lib_target}_test
            ${wdxlinuxosserv_lib_target}_test
            paramd_test
        )
        foreach(memcheck_test_target ${memcheck_test_targets})
            add_test(
                NAME memcheck_${memcheck_test_target}
                COMMAND ${VALGRIND_EXECUTABLE} ${memcheck_valgrind_options} $<TARGET_FILE:${memcheck_test_target}>
            )
            set_tests_properties(memcheck_${memcheck_test_target} PROPERTIES LABELS memcheck)
        endforeach()

        add_custom_target(memcheck
            COMMAND ${CMAKE_CTEST_COMMAND} -L memcheck --output-on-failure
                    --output-junit ${CMAKE_BINARY_DIR}/memcheck-test-results.xml
            DEPENDS ${memcheck_test_targets}
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Running valgrind memcheck on wdx-linux test executables"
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
        # Define combined coverage target that includes all test executables
        setup_target_for_coverage_gcovr_combined(
            NAME coverage
            EXECUTABLES 
                ${wdxlinuxosclient_lib_target}_test
                ${wdxlinuxoscom_lib_target}_test
                ${wdxlinuxosfile_lib_target}_test
                ${wdxlinuxosserv_lib_target}_test
                paramd_test
            EXCLUDE "test-*/*" "inc/*" # do not count test sources or headers towards coverage
        )
    endif()

endif()

if(BUILD_DOC)
    # check if Doxygen is installed
    find_package(Doxygen)
    if(DOXYGEN_FOUND)
        message("Doxygen build started")
        add_custom_target(doc ALL
            WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
            # explicitly use line buffering for doxygen to avoid stdout being interrupted by stderr mid-line
            COMMAND rm -rf "doc/html" && rm -rf "doc/latex" && stdbuf --output=L ${DOXYGEN_EXECUTABLE} "doc/doxygen.config"
            COMMENT "Generating API documentation with Doxygen")
    else(DOXYGEN_FOUND)
        message("Doxygen needs to be installed to generate the doxygen documentation")
    endif(DOXYGEN_FOUND)
endif(BUILD_DOC)
