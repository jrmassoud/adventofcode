add_executable(aoc2026d07_test)

target_sources(aoc2026d07_test PRIVATE
  day7_test.cpp
)

target_link_libraries(aoc2026d07_test PRIVATE
  aoc2026d07_lib
  Catch2::Catch2WithMain
)

target_compile_features(aoc2026d07_test PRIVATE cxx_std_23)

enable_warnings(aoc2026d07_test)

catch_discover_tests(aoc2026d07_test)
