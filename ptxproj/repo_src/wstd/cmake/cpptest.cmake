if(PROJECT_IS_TOP_LEVEL)

    set(CPPTEST_VERSION "2025.1.0")
    find_package(cpptest QUIET)

    if(cpptest_FOUND)
        message(STATUS "cpptest found - static analysis targets will be available")
    else()
        message(STATUS "cpptest not found - static analysis targets will not be available")
    endif()

else()

    message(STATUS "cpptest not directly included - project is not top level")

endif()