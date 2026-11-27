# Unit testing configuration

if(BUILD_TESTING)
    include(CTest)

    set(THREADS_PREFER_PTHREAD_FLAG ON)
    find_package(Threads REQUIRED)

    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTEST gtest_main)
    #include(GoogleTest)
    pkg_check_modules(GMOCK gmock)

    if (NOT GTEST_FOUND)
        set(GTEST_LIBRARIES gtest_main gtest gcov rt)
        set(GMOCK_LIBRARIES gmock)
    endif()

    # Core test files (C++ standard library only)
    set(WSTD_CORE_TESTS
        $<$<BOOL:${WSTD_DEPLOY_CPP20}>:test_byte_ops.cpp>
        test_future.cpp
        $<$<BOOL:${WSTD_DEPLOY_CPP20}>:test_scope_guard.cpp>
        test_string_trim.cpp
    )

    # Tests with system/external dependencies
    set(WSTD_SYSTEM_DEP_TESTS)
    # Note: no test_types.cpp found, but would go here if it existed

    # Tests with POSIX dependencies
    set(WSTD_POSIX_DEP_TESTS)
    if(WSTD_ENABLE_POSIX_DEPS)
        list(APPEND WSTD_POSIX_DEP_TESTS
            test_thread.cpp
        )
    endif()

    add_executable(wstd-tests
        ${WSTD_CORE_TESTS}
        ${WSTD_SYSTEM_DEP_TESTS}
        ${WSTD_POSIX_DEP_TESTS}
    )

    target_include_directories(wstd-tests
        PRIVATE ${CMAKE_SOURCE_DIR}/include
    )

    target_include_directories(wstd-tests PUBLIC
        ${GMOCK_INCLUDE_DIRS}
        ${GTEST_INCLUDE_DIRS}
    )

    target_compile_options(wstd-tests PUBLIC
        ${GMOCK_CFLAGS}
        ${GTEST_CFLAGS}
    )

    target_link_libraries(wstd-tests PRIVATE
        wstd
        ${GTEST_LIBRARIES}
        ${GMOCK_LIBRARIES}
        ${CMAKE_THREAD_LIBS_INIT}
    )

    # Conditionally link additional libraries for POSIX dependencies
    if(WSTD_ENABLE_POSIX_DEPS)
        target_link_libraries(wstd-tests PRIVATE
            rt  # Required for shared memory tests
        )
    endif()

    add_test(NAME wstd-tests COMMAND wstd-tests)

    # Print test configuration summary
    message(STATUS "WSTD Test Configuration:")
    if(WSTD_DEPLOY_CPP20)
        message(STATUS "  c++20 features tests: ENABLED")
    else()
        message(STATUS "  c++20 features tests: DISABLED")
    endif()
    message(STATUS "  Core tests (C++ standard library only): ENABLED")
    if(WSTD_ENABLE_SYSTEM_DEPS)
        message(STATUS "  System-dependent tests: ENABLED (currently none)")
    else()
        message(STATUS "  System-dependent tests: DISABLED")
    endif()
    if(WSTD_ENABLE_POSIX_DEPS)
        message(STATUS "  POSIX-dependent tests: ENABLED")
    else()
        message(STATUS "  POSIX-dependent tests: DISABLED")
    endif()
endif()
