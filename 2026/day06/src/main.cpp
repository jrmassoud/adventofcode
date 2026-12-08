#include "day6.hpp"
#include <fstream>
#include <gsl/gsl>
#include <iostream>
#include <print>
#include <span>

int main(int argc, const char *argv[]) {
    std::span<gsl::czstring> args(argv, argc);
    if (args.size() < 2) {
        std::println(std::cerr, "Usage: {} <input file>", gsl::at(args, 0));
        return 1;
    }

    std::ifstream inputFile(gsl::at(args, 1));
    if (!inputFile) {
        std::println(std::cerr, "Error: Failed to open `{}`", gsl::at(args, 1));
        return 1;
    }

    auto graphRes = readInput(inputFile);
    if (!graphRes) {
        std::println(std::cerr, "Error: Failed to read `{}`: {}",
                     gsl::at(args, 1), graphRes.error());
        return 1;
    }
    auto graph = std::move(*graphRes);

    std::println("=== Part 1 ===");
    auto centerId = graph.getCenterElement();
    if (!centerId) {
        std::println(std::cerr, "Error: No center element found");
        return 1;
    }
    std::println("Center: {}", *centerId);
    std::println();

    std::println("=== Part 2 ===");
    auto coord = graph.getCoordinatesOf(2026, {
                                                  {
                                                      {.x = 47, .y = 30},
                                                      {.x = 29, .y = 59},
                                                      {.x = 56, .y = 35},
                                                  },
                                              });
    if (!coord) {
        std::println(std::cerr, "Error: No coordinate found");
        return 1;
    }
    std::println("Coordinate: {},{}", coord->x, coord->y);

    return 0;
}
