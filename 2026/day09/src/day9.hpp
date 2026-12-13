#pragma once

#include <cstdint>
#include <istream>
#include <unordered_map>
#include <unordered_set>

using Dirs = std::array<bool, 4>;

// indices
constexpr std::size_t kRight = 0;
constexpr std::size_t kUp = 1;
constexpr std::size_t kLeft = 2;
constexpr std::size_t kDown = 3;

struct Coord {
    std::int64_t x;
    std::int64_t y;

    Coord(std::int64_t x, std::int64_t y) : x(x), y(y) {}

    Coord inDir(std::size_t dir) const;

    bool operator==(const Coord &) const = default;
};

template <> struct std::hash<Coord> {
    std::size_t operator()(const Coord &c) const noexcept {
        auto h1 = std::hash<std::int64_t>{}(c.x);
        auto h2 = std::hash<std::int64_t>{}(c.y);

        return h1 ^ (h2 + 0x933779b9 + (h1 << 6) + (h1 >> 2));
    }
};

class Board {
  public:
    Board(std::unordered_map<Coord, Dirs> &&map,
          std::unordered_set<Coord> &&walls, std::int64_t width,
          std::int64_t height);

    void fillCertain();
    void fillLoop();
    std::int64_t getPrintCost() const;

    std::string toString() const;

  private:
    std::int64_t mWidth;
    std::int64_t mHeight;
    std::unordered_map<Coord, Dirs> mMap;
    std::unordered_set<Coord> mWalls;

    bool isDirAllowed(Coord idx, std::size_t dir) const;
    bool isDirRequired(Coord idx, std::size_t dir) const;

    Coord followDir(Coord initial, std::size_t dir) const;
};

Board readInput(std::istream &input);
