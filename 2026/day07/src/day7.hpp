#pragma once

#include "error.hpp"
#include <cstdint>
#include <expected>
#include <istream>
#include <string>

struct Coord {
    std::int64_t x;
    std::int64_t y;

    Coord() : x(0), y(0) {}
    Coord(std::int64_t x, std::int64_t y) : x(x), y(y) {}
};

using Id = std::string;

class Instructions {
  public:
    friend std::expected<Instructions, Error> readInput(std::istream &input);

    std::optional<Coord> findValue(std::string_view name) const;

    ~Instructions();

    Instructions(const Instructions &) = delete;
    Instructions &operator=(const Instructions &) = delete;
    Instructions(Instructions &&) noexcept;
    Instructions &operator=(Instructions &&) noexcept;

  private:
    struct Impl;
    Instructions(std::unique_ptr<Impl> &&impl);
    std::unique_ptr<Impl> mImpl;
};

std::expected<Instructions, Error> readInput(std::istream &input);
