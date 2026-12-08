#include "day6.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Sample input") {
    std::istringstream sampleInput("7-8\n"
                                   "6-9,8\n"
                                   "1-4,6\n"
                                   "5-7,6,2\n"
                                   "9-2,4\n"
                                   "3-1\n"
                                   "8-3");

    auto graph = readInput(sampleInput);
    REQUIRE(graph.has_value());

    auto centerElement = graph->getCenterElement();
    REQUIRE(centerElement.has_value());
    REQUIRE(*centerElement == 6);

    auto coord = graph->getCoordinatesOf(7, {
                                                {
                                                    {.x = 11, .y = 20},
                                                    {.x = 10, .y = 22},
                                                    {.x = 12, .y = 20},
                                                },
                                            });
    REQUIRE(coord.has_value());
    REQUIRE(coord->x == 12);
    REQUIRE(coord->y == 22);
}
