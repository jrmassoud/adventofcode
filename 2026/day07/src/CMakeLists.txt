add_library(aoc2026d07_lib OBJECT)

target_sources(aoc2026d07_lib
  PRIVATE
  day7.cpp
  day7.hpp
  error.hpp
  error.cpp
)

target_compile_features(aoc2026d07_lib PUBLIC cxx_std_23)

target_include_directories(aoc2026d07_lib PUBLIC .)

enable_warnings(aoc2026d07_lib)

target_link_libraries(aoc2026d07_lib PUBLIC Microsoft.GSL::GSL z3::libz3)

add_executable(aoc2026d07)

target_sources(aoc2026d07 PRIVATE main.cpp)

target_link_libraries(aoc2026d07 PRIVATE aoc2026d07_lib)

target_compile_features(aoc2026d07 PRIVATE cxx_std_23)

enable_warnings(aoc2026d07)
