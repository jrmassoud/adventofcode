#include "day6.hpp"
#include <algorithm>
#include <cmath>
#include <expected>
#include <istream>
#include <optional>
#include <queue>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {
std::optional<std::size_t> getDistanceBetweenHelper(
    Id a, Id b, const std::unordered_map<Id, std::vector<Id>> &adjacency) {
    if (a == b) {
        return 0;
    }
    std::queue<std::pair<Id, std::size_t>> queue;
    queue.emplace(a, 0);
    std::unordered_set<Id> visited;
    visited.insert(a);

    while (!queue.empty()) {
        auto [cur, dist] = queue.front();
        queue.pop();

        auto neighborsIt = adjacency.find(cur);
        if (neighborsIt == adjacency.end()) {
            continue;
        }
        const auto &neighbors = neighborsIt->second;

        for (auto next : neighbors) {
            if (next == b) {
                return dist + 1;
            }
            auto [it, inserted] = visited.insert(next);
            if (!inserted) {
                continue;
            }
            queue.emplace(next, dist + 1);
        }
    }

    return std::nullopt;
}
} // namespace

std::expected<Graph, std::string>
Graph::make(std::unordered_map<Id, std::vector<Id>> &&adjacency) {
    auto sideLen = static_cast<std::size_t>(std::sqrt(adjacency.size()));
    if (adjacency.size() != sideLen * sideLen) {
        return std::unexpected("graph is not square");
    }
    std::size_t sideCount = (sideLen - 2) * 4;
    std::size_t intCount = adjacency.size() - sideCount - CORNER_COUNT;

    std::vector<Id> cornersVec;
    std::size_t sides = 0;
    std::size_t ints = 0;
    for (const auto &[from, toVec] : adjacency) {
        switch (toVec.size()) {
        case 2: {
            auto it = std::ranges::lower_bound(cornersVec, from);
            cornersVec.insert(it, from);
            break;
        }
        case 3: {
            sides += 1;
            break;
        }
        case 4: {
            ints += 1;
            break;
        }
        default:
            return std::unexpected(
                std::format("node {} has {} edges", from, toVec.size()));
        }
    }

    if (cornersVec.size() != CORNER_COUNT) {
        return std::unexpected(std::format("{} corners found (expected {})",
                                           cornersVec.size(), CORNER_COUNT));
    }
    if (sides != sideCount) {
        return std::unexpected(
            std::format("{} sides found (expected {})", sides, sideCount));
    }
    if (ints != intCount) {
        return std::unexpected(
            std::format("{} interiors found (expected {})", sides, sideCount));
    }

    std::array<Id, 4> corners = {
        cornersVec.at(0),
        cornersVec.at(1),
        cornersVec.at(2),
        cornersVec.at(3),
    };
    Id origin = corners.at(0);
    std::ranges::sort(corners, [&](const auto &a, const auto &b) {
        return getDistanceBetweenHelper(a, origin, adjacency) <
               getDistanceBetweenHelper(b, origin, adjacency);
    });

    return Graph(std::move(adjacency), corners, sideLen);
}

[[nodiscard]] std::optional<Id> Graph::getCenterElement() const {
    for (const auto &[element, neighbors] : mAdj) {
        if (std::ranges::all_of(
                mCorners | std::views::transform([&](Id corner) {
                    return getDistanceBetween(element, corner);
                }) | std::views::pairwise,
                [](const auto &pair) {
                    return std::get<0>(pair) == std::get<1>(pair);
                })) {
            return element;
        }
    }
    return std::nullopt;
}

[[nodiscard]] std::optional<Coord>
Graph::getCoordinatesOf(Id id, std::array<Coord, 3> fixedPoints) const {
    std::array rawFixedPointsOpts = {
        getRawCoordinatesOf(1),
        getRawCoordinatesOf(2),
        getRawCoordinatesOf(3),
    };
    if (!rawFixedPointsOpts.at(0) || !rawFixedPointsOpts.at(1) ||
        !rawFixedPointsOpts.at(2)) {
        return std::nullopt;
    }
    std::array rawFixedPoints = {
        *rawFixedPointsOpts.at(0),
        *rawFixedPointsOpts.at(1),
        *rawFixedPointsOpts.at(2),
    };
    auto rawCoordOpt = getRawCoordinatesOf(id);
    if (!rawCoordOpt) {
        return std::nullopt;
    }
    auto rawCoord = *rawCoordOpt;

    auto doMult = [](auto v_11, auto v_12, auto v_13, auto v_21, auto v_22,
                     auto v_23, auto w_11, auto w_12, auto w_13, auto w_21,
                     auto w_22, auto w_23, auto x, auto y) {
        // from sympy
        auto x0 = v_13 * v_21;
        auto x1 = v_11 * v_23;
        auto x2 = v_12 * v_23 - v_13 * v_22;
        auto x3 = v_11 * v_22 - v_12 * v_21;
        auto x4 = x0 - x1 + x2 + x3;
        auto x5 = -x0 + x1;
        auto x6 = -v_23;
        auto x7 = v_22 + x6;
        auto x8 = v_21 - v_22;
        auto x9 = v_21 + x6;
        auto x10 = -v_13;
        auto x11 = v_12 + x10;
        auto x12 = v_11 - v_12;
        auto x13 = v_11 + x10;
        return Coord{
            .x = (w_11 * x2 - w_12 * x5 + w_13 * x3 +
                  x * (w_11 * x7 - w_12 * x9 + w_13 * x8) -
                  y * (w_11 * x11 - w_12 * x13 + w_13 * x12)) /
                 x4,
            .y = (w_21 * x2 - w_22 * x5 + w_23 * x3 +
                  x * (w_21 * x7 - w_22 * x9 + w_23 * x8) -
                  y * (w_21 * x11 - w_22 * x13 + w_23 * x12)) /
                 x4,
        };
    };

    return {doMult(
        rawFixedPoints.at(0).x, rawFixedPoints.at(1).x, rawFixedPoints.at(2).x,
        rawFixedPoints.at(0).y, rawFixedPoints.at(1).y, rawFixedPoints.at(2).y,
        fixedPoints.at(0).x, fixedPoints.at(1).x, fixedPoints.at(2).x,
        fixedPoints.at(0).y, fixedPoints.at(1).y, fixedPoints.at(2).y,
        rawCoord.x, rawCoord.y)};
}

Graph::Graph(std::unordered_map<Id, std::vector<Id>> &&adjacency,
             std::array<Id, CORNER_COUNT> corners, std::size_t length)
    : mAdj(std::move(adjacency)), mCorners(corners), mLength(length) {}

std::optional<std::size_t> Graph::getDistanceBetween(Id a, Id b) const {
    return getDistanceBetweenHelper(a, b, mAdj);
}

std::optional<Coord> Graph::getRawCoordinatesOf(Id id) const {
    auto dist00 = getDistanceBetween(id, mCorners.at(0));
    if (!dist00) {
        return std::nullopt;
    }
    auto distL0 = getDistanceBetween(id, mCorners.at(1));
    if (!distL0) {
        return std::nullopt;
    }
    auto dist0L = getDistanceBetween(id, mCorners.at(2));
    if (!dist0L) {
        return std::nullopt;
    }

    auto x = (mLength - 1 + *dist00 - *distL0) / 2;
    auto y = (mLength - 1 + *dist00 - *dist0L) / 2;
    return {
        {.x = static_cast<std::int64_t>(x), .y = static_cast<std::int64_t>(y)}};
}

std::expected<Graph, std::string> readInput(std::istream &input) {
    std::unordered_map<Id, std::vector<Id>> adjacencies;

    std::string lineBuf;
    std::size_t no = 0;
    while (std::getline(input, lineBuf)) {
        std::string_view line(lineBuf);
        no++;

        while (!line.empty() && std::isspace(line.at(0)) != 0) {
            line = line.substr(1);
        }
        while (!line.empty() && std::isspace(line.at(line.size() - 1)) != 0) {
            line = line.substr(0, line.size() - 1);
        }

        auto splitIdx = line.find('-');
        if (splitIdx == std::string_view::npos) {
            return std::unexpected(std::format("no `-` on line {}", no));
        }
        if (splitIdx == line.size() - 1) {
            return std::unexpected(std::format("line {} ends in `-`", no));
        }

        auto fromStr = line.substr(0, splitIdx);
        auto toStr = line.substr(splitIdx + 1);

        Id from = 0;
        auto [ptr, ec] = std::from_chars(fromStr.data(),
                                         fromStr.data() + fromStr.size(), from);
        if (ec != std::errc() || ptr != fromStr.data() + fromStr.size()) {
            return std::unexpected(std::format(
                "failed to parse `{}` on line `{}`: {}", std::string(fromStr),
                no, std::make_error_code(ec).message()));
        }

        for (const auto toVal : std::views::split(toStr, ',')) {
            Id to = 0;
            auto [ptr, ec] =
                std::from_chars(toVal.data(), toVal.data() + toVal.size(), to);
            if (ec != std::errc() || ptr != toVal.data() + toVal.size()) {
                return std::unexpected(
                    std::format("failed to parse `{}` on line `{}`: {}",
                                std::string(toVal.begin(), toVal.end()), no,
                                std::make_error_code(ec).message()));
            }

            auto [itFrom, insertedFrom] =
                adjacencies.try_emplace(from, std::vector{to});
            if (!insertedFrom) {
                auto it = std::lower_bound(itFrom->second.begin(),
                                           itFrom->second.end(), to);
                if (it == itFrom->second.end() || *it != to) {
                    itFrom->second.insert(it, to);
                }
            }
            auto [itTo, insertedTo] =
                adjacencies.try_emplace(to, std::vector{from});
            if (!insertedTo) {
                auto it = std::lower_bound(itTo->second.begin(),
                                           itTo->second.end(), from);
                if (it == itTo->second.end() || *it != from) {
                    itTo->second.insert(it, from);
                }
            }
        }
    }

    return Graph::make(std::move(adjacencies))
        .transform_error([](const auto &e) {
            return std::format("failed to buid graph: {}", e);
        });
}
