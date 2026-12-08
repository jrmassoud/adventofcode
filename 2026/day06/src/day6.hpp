#pragma once

#include <array>
#include <cstdint>
#include <expected>
#include <istream>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

struct Coord {
    std::int64_t x;
    std::int64_t y;
};

using Id = std::uint64_t;


constexpr std::size_t CORNER_COUNT = 4;

class Graph {
  public:
    static std::expected<Graph, std::string>
    make(std::unordered_map<Id, std::vector<Id>> &&adjacency);

    Graph(const Graph &) = delete;
    Graph &operator=(const Graph &) = delete;
    Graph(Graph &&) = default;
    Graph &operator=(Graph &&) = default;
    ~Graph() = default;

    [[nodiscard]] std::optional<Id> getCenterElement() const;

    [[nodiscard]] std::optional<Coord>
    getCoordinatesOf(Id id, std::array<Coord, 3> fixedPoints) const;

  private:
    Graph(std::unordered_map<Id, std::vector<Id>> &&adjacency,
          std::array<Id, CORNER_COUNT> corners, std::size_t length);

    std::optional<std::size_t> getDistanceBetween(Id a, Id b) const;
    std::optional<Coord> getRawCoordinatesOf(Id id) const;

    std::unordered_map<Id, std::vector<Id>> mAdj;
    std::array<Id, CORNER_COUNT> mCorners;
    std::size_t mLength;
};

std::expected<Graph, std::string> readInput(std::istream &input);
