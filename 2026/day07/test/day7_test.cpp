#include "day7.hpp"
#include <catch2/catch_test_macros.hpp>
#include <spanstream>

using namespace std::string_view_literals;

constexpr std::string_view kSampleInput = "A is at 10606,13707\n"
                                          "B is +17,-161 from A\n"
                                          "C is -91,+60 from D\n"
                                          "E is at 10379,13888\n"
                                          "G is +0,-0 from H\n"
                                          "SHOVEL is between F and C\n"
                                          "F is at 9960,13817\n"
                                          "D is between E and B"sv;

TEST_CASE("Sample input") {
    std::ispanstream input(kSampleInput);
    auto instructionsRes = readInput(input);
    REQUIRE(instructionsRes.has_value());
    const auto instructions = std::move(*instructionsRes);

    constexpr auto kShovelName = "SHOVEL"sv;
    auto shovelPosOpt = instructions.findValue(kShovelName);
    REQUIRE(shovelPosOpt.has_value());
    const auto shovelPos = *shovelPosOpt;

    REQUIRE(shovelPos.x == 10185);
    REQUIRE(shovelPos.y == 13797);
}
