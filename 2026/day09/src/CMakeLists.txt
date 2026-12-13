add_library(aoc2026d09_lib OBJECT)

target_sources(aoc2026d09_lib
  PRIVATE
  day9.hpp
  day9.cpp
)

target_compile_features(aoc2026d09_lib PUBLIC cxx_std_23)

target_include_directories(aoc2026d09_lib PUBLIC .)

enable_warnings(aoc2026d09_lib)

target_link_libraries(aoc2026d09_lib PUBLIC Microsoft.GSL::GSL)

add_executable(aoc2026d09)

target_sources(aoc2026d09 PRIVATE main.cpp)

target_link_libraries(aoc2026d09 PRIVATE aoc2026d09_lib)

target_compile_features(aoc2026d09 PRIVATE cxx_std_23)

enable_warnings(aoc2026d09)
