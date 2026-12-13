// For a solution that works on the general case I would need to write (or just
// use) a SAT solver (Z3 is magic), but this is good enough for most cases
// including the problem so I'm happy.

#include "day9.hpp"
#include <format>
#include <fstream>
#include <gsl/gsl>
#include <iostream>
#include <print>
#include <span>

namespace {
void run(std::span<gsl::czstring> args) {
    if (args.size() < 2) {
        std::println(std::cerr, "Usage: {} <input file>", gsl::at(args, 0));
        throw std::runtime_error("no argument provided");
    }

    std::ifstream inputFile(gsl::at(args, 1));
    if (!inputFile) {
        throw std::runtime_error(
            std::format("failed to open `{}`", gsl::at(args, 1)));
    }

    Board board = readInput(inputFile);

    std::println("=== Part 1 ===");
    board.fillCertain();
    const auto filledPrintCost = board.getPrintCost();
    std::println("Print cost: {}", filledPrintCost);
    std::println();

    std::println("=== Part 2 ===");
    board.fillLoop();
    const auto loopedPrintCost = board.getPrintCost();
    std::println("Print cost: {}", loopedPrintCost);
}
} // namespace

int main(const int argc, const char *argv[]) {
    std::span<gsl::czstring> args(argv, static_cast<std::size_t>(argc));
    try {
        run(args);
        return 0;
    } catch (const std::exception &e) {
        std::println(std::cerr, "Error: {}", e.what());
        return 1;
    }
}
