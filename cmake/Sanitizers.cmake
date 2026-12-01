
include(CheckCSourceCompiles)

function(project_enable_sanitizers target)
  if(NOT ENABLE_SANITIZERS)
    return()
  endif()

  if(MSVC)
    # MSVC and clang-cl AddressSanitizer support.
    set(CMAKE_REQUIRED_FLAGS "/fsanitize=address")

    check_c_source_compiles(
            "int main(void) { return 0; }"
            PROJECT_HAS_MSVC_ASAN
        )

    unset(CMAKE_REQUIRED_FLAGS)

    if(PROJECT_HAS_MSVC_ASAN)
      target_compile_options(${target} PRIVATE
                "$<$<CONFIG:Debug>:/fsanitize=address>"
            )

      set_property(TARGET ${target} PROPERTY
          MSVC_RUNTIME_LIBRARY "MultiThreadedDLL"
      )

      message(STATUS
                "AddressSanitizer enabled for ${target} (Debug)"
            )
    else()
      message(STATUS
                "AddressSanitizer is not supported by this compiler setup"
            )
    endif()

    message(STATUS
            "LeakSanitizer and UBSan are not available through MSVC"
        )

  elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    # Check AddressSanitizer with both compile and link flags.
    set(CMAKE_REQUIRED_FLAGS "-fsanitize=address")
    set(CMAKE_REQUIRED_LINK_OPTIONS "-fsanitize=address")

    check_c_source_compiles(
            "int main(void) { return 0; }"
            PROJECT_HAS_LINKABLE_ASAN
        )

    # Check UndefinedBehaviorSanitizer.
    set(CMAKE_REQUIRED_FLAGS "-fsanitize=undefined")
    set(CMAKE_REQUIRED_LINK_OPTIONS "-fsanitize=undefined")

    check_c_source_compiles(
            "int main(void) { return 0; }"
            PROJECT_HAS_LINKABLE_UBSAN
        )

    unset(CMAKE_REQUIRED_FLAGS)
    unset(CMAKE_REQUIRED_LINK_OPTIONS)

    if(PROJECT_HAS_LINKABLE_ASAN)
      target_compile_options(${target} PRIVATE
                "$<$<CONFIG:Debug>:-fsanitize=address>"
                "$<$<CONFIG:Debug>:-fno-omit-frame-pointer>"
            )

      target_link_options(${target} PRIVATE
                "$<$<CONFIG:Debug>:-fsanitize=address>"
            )

      message(STATUS
                "AddressSanitizer enabled for ${target} (Debug)"
            )
    else()
      message(STATUS
                "AddressSanitizer is not supported by this compiler setup"
            )
    endif()

    if(PROJECT_HAS_LINKABLE_UBSAN)
      target_compile_options(${target} PRIVATE
                "$<$<CONFIG:Debug>:-fsanitize=undefined>"
            )

      target_link_options(${target} PRIVATE
                "$<$<CONFIG:Debug>:-fsanitize=undefined>"
            )

      message(STATUS
                "UndefinedBehaviorSanitizer enabled for ${target} (Debug)"
            )
    else()
      message(STATUS
                "UndefinedBehaviorSanitizer is not supported by this compiler setup"
            )
    endif()

    if(PROJECT_HAS_LINKABLE_ASAN)
      message(STATUS
                "Leak detection depends on AddressSanitizer runtime/platform support"
            )
    endif()

  else()
    message(STATUS
            "Sanitizers are not configured for compiler: ${CMAKE_C_COMPILER_ID}"
        )
  endif()
endfunction()

