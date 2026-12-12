// I feel pretty bad about this one. Had to look online for the hint that it's
// not solvable through iteration. I went down the dynamic programming path for
// far too long, and then I just didn't feel like writing a Gaussian elimination
// solver.

#include "day7.hpp"
#include <format>
#include <fstream>
#include <gsl/gsl>
#include <iostream>
#include <print>
#include <span>

namespace {
std::expected<void, Error> tryMain(std::span<gsl::czstring> args) {
    using namespace std::string_view_literals;

    if (args.size() < 2) {
        std::println(std::cerr, "Usage: {} <input file>", gsl::at(args, 0));
        return std::unexpected(Error("no input provided"));
    }

    std::ifstream input(gsl::at(args, 1));
    if (!input) {
        return std::unexpected(
            std::format("failed to open `{}` for reading", gsl::at(args, 1)));
    }

    auto instructionsRes = readInput(input);
    if (!instructionsRes) {
        return std::unexpected(
            std::move(instructionsRes.error())
                .context(std::format("failed to read `{}`", gsl::at(args, 1))));
    }
    const auto instructions = std::move(*instructionsRes);

    std::println("=== Part 1 ===");

    constexpr auto kShovelName = "SHOVEL"sv;
    auto shovelPosOpt = instructions.findValue(kShovelName);
    if (!shovelPosOpt) {
        return std::unexpected(Error("failed to find SHOVEL"));
    }
    const auto shovelPos = *shovelPosOpt;

    std::println("Position: {},{}", shovelPos.x, shovelPos.y);
    std::println();

    std::println("=== Part 2 ===");

    constexpr auto kXName = "X"sv;
    auto xPosOpt = instructions.findValue(kXName);
    if (!xPosOpt) {
        return std::unexpected(Error("failed to find X"));
    }
    const auto xPos = *xPosOpt;

    std::println("Position: {},{}", xPos.x, xPos.y);

    return {};
}
} // namespace

int main(int argc, const char *argv[]) {
    const std::span<gsl::czstring> args(argv, argc);

    const auto res = tryMain(args);
    if (!res) {
        std::println(std::cerr, "Error: {}", res.error().toString());
        return 1;
    }

    return 0;
}
