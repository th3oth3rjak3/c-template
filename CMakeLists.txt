cmake_minimum_required(VERSION 3.28)

project(my_project
    VERSION 1.0.0
    LANGUAGES C
)

# Build options.
option(ENABLE_PIC "Enable position-independent code for the static library" OFF)
option(ENABLE_SANITIZERS "Enable supported sanitizers in Debug builds" ON)

include(GNUInstallDirs)

if(PROJECT_IS_TOP_LEVEL)
    # Require strict C17 for top-level targets and export compile_commands.json.
    set(CMAKE_C_STANDARD 17)
    set(CMAKE_C_STANDARD_REQUIRED ON)
    set(CMAKE_C_EXTENSIONS OFF)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    include(CTest)
    include(CMakePackageConfigHelpers)
endif()

# Project-specific CMake modules.
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/CompilerWarnings.cmake")
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/Sanitizers.cmake")

# Static library.
add_library(${PROJECT_NAME}_lib STATIC
    src/lib/math_utils.c
)

add_library(${PROJECT_NAME}::${PROJECT_NAME}_lib ALIAS ${PROJECT_NAME}_lib)

set_target_properties(${PROJECT_NAME}_lib PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)

target_include_directories(${PROJECT_NAME}_lib
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

project_enable_warnings(${PROJECT_NAME}_lib)
project_enable_sanitizers(${PROJECT_NAME}_lib)

if(ENABLE_PIC)
    set_target_properties(${PROJECT_NAME}_lib PROPERTIES
        POSITION_INDEPENDENT_CODE ON
    )
endif()

if(PROJECT_IS_TOP_LEVEL)
    # Executable.
    add_executable(${PROJECT_NAME}
        src/main.c
    )

    target_link_libraries(${PROJECT_NAME} PRIVATE
        ${PROJECT_NAME}::${PROJECT_NAME}_lib
    )

    project_enable_warnings(${PROJECT_NAME})
    project_enable_sanitizers(${PROJECT_NAME})

    # Tests.
    if(BUILD_TESTING)
        add_executable(${PROJECT_NAME}_tests
            tests/test_main.c
            tests/math_utils_test.c
        )

        target_include_directories(${PROJECT_NAME}_tests SYSTEM PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/third_party/utest"
        )

        target_link_libraries(${PROJECT_NAME}_tests PRIVATE
            ${PROJECT_NAME}::${PROJECT_NAME}_lib
        )

        project_enable_warnings(${PROJECT_NAME}_tests)
        project_enable_sanitizers(${PROJECT_NAME}_tests)

        add_test(
            NAME unit_tests
            COMMAND ${PROJECT_NAME}_tests
        )
    endif()

    # Package configuration.
    configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ProjectConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
        INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
    )

    # Installation.
    install(
        TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    )

    install(
        TARGETS ${PROJECT_NAME}_lib
        EXPORT ${PROJECT_NAME}Targets
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        INCLUDES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    )

    # Public headers.
    install(
        DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    )

    # Export library targets.
    install(
        EXPORT ${PROJECT_NAME}Targets
        FILE ${PROJECT_NAME}Targets.cmake
        NAMESPACE ${PROJECT_NAME}::
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
    )

    # Install package configuration.
    install(
        FILES "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
    )
endif()

