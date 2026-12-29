cmake_minimum_required(VERSION 3.20)

project(OpenSearch
    VERSION 0.1.0
    DESCRIPTION "A universal, open-source discovery platform"
    LANGUAGES C
)

include(CTest)

option(OPENSEARCH_ENABLE_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(OPENSEARCH_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

function(opensearch_configure_target target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        if(OPENSEARCH_ENABLE_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion
            -Wshadow -Wstrict-prototypes -Wmissing-prototypes
        )
        if(OPENSEARCH_ENABLE_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
        if(OPENSEARCH_ENABLE_SANITIZERS)
            target_compile_options(${target} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
            target_link_options(${target} PRIVATE -fsanitize=address,undefined)
        endif()
    endif()
endfunction()

add_library(opensearch_core STATIC
    src/core/version.c
)
target_include_directories(opensearch_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
opensearch_configure_target(opensearch_core)

add_executable(opensearch
    src/app/main.c
)
target_link_libraries(opensearch PRIVATE opensearch_core)
opensearch_configure_target(opensearch)

if(BUILD_TESTING)
    add_executable(test_version
        tests/unit/test_version.c
    )
    target_link_libraries(test_version PRIVATE opensearch_core)
    opensearch_configure_target(test_version)
    add_test(NAME version COMMAND test_version)
endif()
