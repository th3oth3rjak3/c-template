include(FetchContent)

FetchContent_Declare(
    utest
    GIT_REPOSITORY https://github.com/sheredom/utest.h.git
    GIT_TAG        main
)
FetchContent_MakeAvailable(utest)

function(add_utest target_name source_file)
    add_executable(${target_name} ${source_file})
    target_include_directories(${target_name} PRIVATE ${utest_SOURCE_DIR})
    target_link_libraries(${target_name} PRIVATE c_template_core)

    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /WX)
    else()
        target_compile_options(${target_name} PRIVATE
            -Wall -Wextra -Wpedantic -Werror
            -g -O1
            -fsanitize=address,undefined
        )
        target_link_options(${target_name} PRIVATE
            -fsanitize=address,undefined
        )
    endif()

    add_test(NAME ${target_name} COMMAND ${target_name})
endfunction()

add_utest(test_sample test_sample.c)