# Require CMake 3.20 or newer.
cmake_minimum_required(VERSION 3.20)

# Declare the project name and the programming languages it uses.
project(c_template LANGUAGES C)

# Configure C language standards and compile_commands.json output.
function(setup_c_standards)
    # Use the ISO C17 language standard.
    set(CMAKE_C_STANDARD 17 PARENT_SCOPE)

    # Require C17 support from the compiler.
    set(CMAKE_C_STANDARD_REQUIRED ON PARENT_SCOPE)

    # Disable compiler-specific C language extensions.
    set(CMAKE_C_EXTENSIONS OFF PARENT_SCOPE)

    # Generate compile_commands.json for tools that need compilation information (such as clangd).
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON PARENT_SCOPE)
endfunction()

# Enable strict compiler warnings for a target (MSVC vs. GCC/Clang).
function(apply_strict_warnings target_name)
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4)
    else()
        target_compile_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

# Core library holds testable logic without main() so test binaries do not collide.
function(add_core_library)
    add_library(c_template_core STATIC
        src/sample.c
    )

    target_include_directories(c_template_core
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>
    )

    apply_strict_warnings(c_template_core)
endfunction()

# Define the executable and link it to the core library.
function(add_app_executable)
    add_executable(${PROJECT_NAME}
        src/main.c
    )

    target_link_libraries(${PROJECT_NAME} PRIVATE c_template_core)
    apply_strict_warnings(${PROJECT_NAME})
endfunction()

setup_c_standards()
add_core_library()
add_app_executable()

# Build and run the application using the generator-resolved executable path.
add_custom_target(run
    COMMAND $<TARGET_FILE:${PROJECT_NAME}>
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY $<TARGET_FILE_DIR:${PROJECT_NAME}>
    USES_TERMINAL
)

# Default tests ON for top-level builds, OFF when included as a subproject.
# Kept in directory scope rather than a function so ctest registers targets properly.
set(_default_build_tests OFF)
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    set(_default_build_tests ON)
endif()
option(C_TEMPLATE_BUILD_TESTS "Build unit tests" ${_default_build_tests})

if(C_TEMPLATE_BUILD_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    enable_testing()
    add_subdirectory(tests)
endif()