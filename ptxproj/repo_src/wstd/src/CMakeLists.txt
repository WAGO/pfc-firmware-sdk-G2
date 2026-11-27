option(WSTD_DEPLOY_FUTURE "Enable deployment of future.hpp file" ON)
option(WSTD_DEPLOY_TSR "Enable TSR for unit tests" ON)
# Options for controlling compilation of modules with external dependencies
option(WSTD_ENABLE_SYSTEM_DEPS "Enable compilation of modules with system dependencies" ON)
option(WSTD_ENABLE_POSIX_DEPS "Enable compilation of modules with POSIX dependencies" ON)

# Create the static library
add_library(wstd STATIC)
set_target_properties(wstd PROPERTIES LINKER_LANGUAGE CXX)

# Core source files (C++ standard library only)
set(WSTD_CORE_SOURCES
    $<$<BOOL:${WSTD_DEPLOY_CPP20}>:byte_ops.cpp>
    export.cpp
    future.cpp
    $<$<BOOL:${WSTD_DEPLOY_CPP20}>:scope_guard.cpp>
    string_trim.cpp
    $<$<BOOL:${WSTD_DEPLOY_TSR}>:tsr.cpp>
)

# Sources with system/external dependencies
set(WSTD_SYSTEM_DEP_SOURCES)
if(WSTD_ENABLE_SYSTEM_DEPS)
    list(APPEND WSTD_SYSTEM_DEP_SOURCES
        types.cpp     # depends on cxxabi.h (GCC-specific)
    )
endif()

# Sources with POSIX dependencies
set(WSTD_POSIX_DEP_SOURCES)
if(WSTD_ENABLE_POSIX_DEPS)
    list(APPEND WSTD_POSIX_DEP_SOURCES
        thread.cpp          # depends on pthread.h
    )
endif()

# Add source files (only .cpp files needed for compilation)
target_sources(wstd
    PRIVATE
        ${WSTD_CORE_SOURCES}
        ${WSTD_SYSTEM_DEP_SOURCES}
        ${WSTD_POSIX_DEP_SOURCES}
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/../include
        FILES
            $<$<BOOL:${WSTD_DEPLOY_CPP20}>:${CMAKE_CURRENT_SOURCE_DIR}/../include/wago/byte_ops.hpp>
            ${CMAKE_CURRENT_SOURCE_DIR}/../include/wago/export.hpp
            $<$<BOOL:${WSTD_DEPLOY_FUTURE}>:${CMAKE_CURRENT_SOURCE_DIR}/../include/wago/future.hpp>
            $<$<BOOL:${WSTD_DEPLOY_CPP20}>:${CMAKE_CURRENT_SOURCE_DIR}/../include/wago/scope_guard.hpp>
            ${CMAKE_CURRENT_SOURCE_DIR}/../include/wago/string_trim.hpp
            $<$<BOOL:${WSTD_ENABLE_SYSTEM_DEPS}>:${CMAKE_CURRENT_SOURCE_DIR}/../include/wago/types.hpp>
            $<$<BOOL:${WSTD_ENABLE_POSIX_DEPS}>:${CMAKE_CURRENT_SOURCE_DIR}/../include/wago/thread.hpp>
            $<$<BOOL:${WSTD_DEPLOY_TSR}>:${CMAKE_CURRENT_SOURCE_DIR}/../include/wago/tsr.hpp>
)

# Make headers available to clients that link this library
target_include_directories(wstd
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
        $<INSTALL_INTERFACE:include>
)

# Enable position-independent code for static library
set_target_properties(wstd PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# Private compile options (internal implementation details)
target_compile_options(wstd
    PRIVATE
        -Werror
        -Wall
        -Wextra
        -Wpedantic
        -Wno-psabi  # Suppress ABI warnings
)

# Link libraries for POSIX dependencies
if(WSTD_ENABLE_POSIX_DEPS)
    target_link_libraries(wstd
        PRIVATE
            pthread  # Required for thread.cpp
    )
endif()

# Print configuration summary
message(STATUS "WSTD Library Configuration:")
if(WSTD_DEPLOY_CPP20)
    message(STATUS "  Deployment of c++20 and above features: ENABLED")
else()
    message(STATUS "  Deployment of c++20 and above features: DISABLED")
endif()
if(WSTD_DEPLOY_FUTURE)
    message(STATUS "  Deployment of future.hpp header: ENABLED")
else()
    message(STATUS "  Deployment of future.hpp header: DISABLED")
endif()
message(STATUS "  Core modules (C++ standard library only): ENABLED")
if(WSTD_ENABLE_SYSTEM_DEPS)
    message(STATUS "  System-dependent modules: ENABLED")
else()
    message(STATUS "  System-dependent modules: DISABLED")
endif()
if(WSTD_ENABLE_POSIX_DEPS)
    message(STATUS "  POSIX-dependent modules: ENABLED")
else()
    message(STATUS "  POSIX-dependent modules: DISABLED")
endif()

# Future dependencies can be added here
#target_link_libraries(wstd
#    PUBLIC
#        # Libraries that clients also need
#    PRIVATE
#        # Libraries only used internally
#)
