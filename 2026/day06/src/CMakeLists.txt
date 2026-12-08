add_library(aoc2026d06_lib OBJECT)

target_sources(aoc2026d06_lib
  PRIVATE
    day6.cpp
  PUBLIC
    day6.hpp
)

target_compile_features(aoc2026d06_lib PUBLIC cxx_std_23)

target_include_directories(aoc2026d06_lib PUBLIC .)

target_link_libraries(aoc2026d06_lib PUBLIC Microsoft.GSL::GSL)

enable_warnings(aoc2026d06_lib)

add_executable(aoc2026d06)

target_sources(aoc2026d06 PRIVATE main.cpp)

target_link_libraries(aoc2026d06 PRIVATE aoc2026d06_lib)

target_compile_features(aoc2026d06 PRIVATE cxx_std_23)

enable_warnings(aoc2026d06)
