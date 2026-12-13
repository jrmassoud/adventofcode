cmake_minimum_required(VERSION 4.1)
project(aoc2026d09)

find_package(Catch2 3 REQUIRED)
include(CTest)
include(Catch)

find_package(Microsoft.GSL REQUIRED)

function(enable_warnings target)
  target_compile_options(${target} PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -pedantic>
  )
endfunction()

add_subdirectory(src)
add_subdirectory(test)
