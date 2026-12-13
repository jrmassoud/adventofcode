#include "day9.hpp"
#include <algorithm>
#include <cstdint>
#include <istream>
#include <string>

namespace {
constexpr std::string_view stripWhitespace(std::string_view str) {
    while (!str.empty() &&
           std::isspace(static_cast<unsigned char>(str.front())) != 0) {
        str.remove_prefix(1);
    }
    while (!str.empty() &&
           std::isspace(static_cast<unsigned char>(str.back())) != 0) {
        str.remove_suffix(1);
    }

    return str;
}
} // namespace

Board::Board(std::unordered_map<Coord, Dirs> &&map,
             std::unordered_set<Coord> &&walls, std::int64_t width,
             std::int64_t height)
    : mWidth(width), mHeight(height), mMap(std::move(map)),
      mWalls(std::move(walls)) {}

void Board::fillCertain() {
    while (true) {
        bool modified = false;

        for (std::int64_t y = 0; y < mHeight; y++) {
            for (std::int64_t x = 0; x < mWidth; x++) {
                const Coord idx(x, y);
                if (mWalls.contains(idx) || mMap.contains(idx)) {
                    continue;
                }

                Dirs allowedDirs({false, false, false, false});
                Dirs requiredDirs({false, false, false, false});

                for (std::size_t dir = 0; dir < 4; dir++) {
                    if (isDirAllowed(idx, dir)) {
                        allowedDirs.at(dir) = true;
                    }
                    if (isDirRequired(idx, dir)) {
                        requiredDirs.at(dir) = true;
                    }
                }

                if (std::ranges::count(requiredDirs, true) == 2) {
                    modified |= mMap.emplace(idx, requiredDirs).second;
                } else if (std::ranges::count(allowedDirs, true) == 2) {
                    modified |= mMap.emplace(idx, allowedDirs).second;
                }
            }
        }

        if (!modified) {
            break;
        }
    }
}

void Board::fillLoop() {
    while (true) {
        bool modified = false;

        for (std::int64_t y = 0; y < mHeight; y++) {
            for (std::int64_t x = 0; x < mWidth; x++) {
                const Coord idx(x, y);
                if (mWalls.contains(idx) || mMap.contains(idx)) {
                    continue;
                }

                Dirs allowedDirs({false, false, false, false});
                Dirs requiredDirs({false, false, false, false});

                for (std::size_t dir = 0; dir < 4; dir++) {
                    if (isDirAllowed(idx, dir)) {
                        allowedDirs.at(dir) = true;
                    }
                    if (isDirRequired(idx, dir)) {
                        requiredDirs.at(dir) = true;
                    }
                }

                const auto requiredCount =
                    std::ranges::count(requiredDirs, true);
                const auto allowedCount = std::ranges::count(allowedDirs, true);

                if (requiredCount == 1 && allowedCount > 2) {
                    for (std::size_t requiredDir = 0; requiredDir < 4;
                         requiredDir++) {
                        if (!requiredDirs.at(requiredDir)) {
                            continue;
                        }

                        const auto end = followDir(idx, requiredDir);

                        for (std::size_t dir = 0; dir < 4; dir++) {
                            if (idx.inDir(dir) == end) {
                                allowedDirs.at(dir) = false;
                            }
                        }
                    }
                }

                if (requiredCount == 2) {
                    modified |= mMap.emplace(idx, requiredDirs).second;
                } else if (allowedCount == 2) {
                    modified |= mMap.emplace(idx, allowedDirs).second;
                }
            }
        }

        if (!modified) {
            break;
        }
    }
}

std::int64_t Board::getPrintCost() const {
    std::int64_t total = 0;

    for (std::int64_t y = 0; y < mHeight; y++) {
        for (std::int64_t x = 0; x < mWidth; x++) {
            const std::int64_t positionFactor = 1 + y + 1000 * x;
            const auto it = mMap.find(Coord(x, y));
            if (it == mMap.end()) {
                continue;
            }
            const auto dirs = it->second;

            if (dirs == Dirs({false, true, false, true})) {
                total += 2 * positionFactor;
            } else if (dirs == Dirs({true, false, true, false})) {
                total += 3 * positionFactor;
            } else if (dirs == Dirs({true, false, false, true})) {
                total += 5 * positionFactor;
            } else if (dirs == Dirs({false, false, true, true})) {
                total += 7 * positionFactor;
            } else if (dirs == Dirs({true, true, false, false})) {
                total += 11 * positionFactor;
            } else if (dirs == Dirs({false, true, true, false})) {
                total += 13 * positionFactor;
            }
        }
    }

    return total;
}

std::string Board::toString() const {
    std::string r;
    r.reserve(mWidth * mHeight + mHeight);

    for (std::int64_t y = 0; y < mHeight; y++) {
        for (std::int64_t x = 0; x < mWidth; x++) {
            const Coord coord(x, y);
            if (mWalls.contains(coord)) {
                r += '#';
                continue;
            }

            const auto it = mMap.find(coord);
            if (it == mMap.end()) {
                r += '.';
                continue;
            }
            const auto dirs = it->second;

            if (dirs == Dirs({false, true, false, true})) {
                r += '|';
            } else if (dirs == Dirs({true, false, true, false})) {
                r += '-';
            } else if (dirs == Dirs({true, false, false, true})) {
                r += 'F';
            } else if (dirs == Dirs({false, false, true, true})) {
                r += '7';
            } else if (dirs == Dirs({true, true, false, false})) {
                r += 'L';
            } else if (dirs == Dirs({false, true, true, false})) {
                r += 'J';
            }
        }
        if (y + 1 < mHeight) {
            r += '\n';
        }
    }

    return r;
}

bool Board::isDirAllowed(Coord idx, std::size_t dir) const {
    Coord to = idx.inDir(dir);

    if (mWalls.contains(to)) {
        return false;
    }

    const auto it = mMap.find(to);
    if (it == mMap.end()) {
        return true;
    }
    return it->second.at((dir + 2) % 4);
}

bool Board::isDirRequired(Coord idx, std::size_t dir) const {
    Coord to = idx.inDir(dir);

    if (mWalls.contains(to)) {
        return false;
    }

    const auto it = mMap.find(to);
    if (it == mMap.end()) {
        return false;
    }
    return it->second.at((dir + 2) % 4);
}

Coord Board::followDir(Coord initial, std::size_t dir) const {
    Coord idx = initial.inDir(dir);

    decltype(mMap.begin()) it;
    while (idx != initial && (it = mMap.find(idx)) != mMap.end()) {
        auto fromDir = (dir + 2) % 4;
        for (std::size_t nextDir = 0; nextDir < 4; nextDir++) {
            if (fromDir != nextDir && it->second.at(nextDir)) {
                dir = nextDir;
                break;
            }
        }
        idx = idx.inDir(dir);
    }

    return idx;
}

Board readInput(std::istream &input) {
    std::unordered_map<Coord, Dirs> data;
    std::unordered_set<Coord> walls;

    std::string lineBuf;

    if (!std::getline(input, lineBuf)) {
        if (!input.eof()) {
            throw std::runtime_error("failed to read input");
        }
        throw std::runtime_error("empty input");
    }
    std::string_view line = stripWhitespace(lineBuf);
    const std::size_t lineWidth = line.length();

    std::size_t lineNo = 1;
    std::int64_t y = 0;
    while (true) {
        if (line.length() != lineWidth) {
            throw std::runtime_error(
                std::format("line {} is {} characters (expected {})", lineNo,
                            line.length(), lineWidth));
        }

        std::int64_t x = 0;
        for (const char ch : line) {
            switch (ch) {
            case '.':
                break;
            case '#':
                walls.emplace(x, y);
                break;
            case '|':
                data.emplace(Coord(x, y), Dirs({false, true, false, true}));
                break;
            case '-':
                data.emplace(Coord(x, y), Dirs({true, false, true, false}));
                break;
            case 'F':
                data.emplace(Coord(x, y), Dirs({true, false, false, true}));
                break;
            case '7':
                data.emplace(Coord(x, y), Dirs({false, false, true, true}));
                break;
            case 'L':
                data.emplace(Coord(x, y), Dirs({true, true, false, false}));
                break;
            case 'J':
                data.emplace(Coord(x, y), Dirs({false, true, true, false}));
                break;
            default:
                throw std::runtime_error(std::format(
                    "unexpected character `{}` on line {}", ch, lineNo));
            }
            x++;
        }

        if (!std::getline(input, lineBuf)) {
            break;
        }
        y++;
        lineNo++;
        line = stripWhitespace(lineBuf);
    }

    if (!input.eof()) {
        throw std::runtime_error("stream error reading input");
    }

    const auto width = static_cast<std::int64_t>(lineWidth);
    const auto height = static_cast<std::int64_t>(lineNo);

    for (std::int64_t i = 0; i < width; ++i) {
        walls.emplace(i, -1);
        walls.emplace(i, height);
    }
    for (std::int64_t i = 0; i < height; ++i) {
        walls.emplace(-1, i);
        walls.emplace(width, i);
    }

    return Board(std::move(data), std::move(walls), width, height);
}

Coord Coord::inDir(std::size_t dir) const {
    dir = dir % 4;
    if (dir == kRight) {
        return Coord(x + 1, y);
    }
    if (dir == kUp) {
        return Coord(x, y - 1);
    }
    if (dir == kLeft) {
        return Coord(x - 1, y);
    }
    return Coord(x, y + 1);
}
