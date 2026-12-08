add_executable(aoc2026d06_test)

target_sources(aoc2026d06_test PRIVATE
  day6_test.cpp
)

target_link_libraries(aoc2026d06_test PRIVATE
  aoc2026d06_lib
  Catch2::Catch2WithMain
)

target_compile_features(aoc2026d06_test PRIVATE cxx_std_23)

enable_warnings(aoc2026d06_test)

catch_discover_tests(aoc2026d06_test)
