#include "day7.hpp"
#include <concepts>
#include <format>
#include <unordered_map>
#include <z3++.h>

namespace {
template <std::integral T>
std::expected<T, Error> parseInt(std::string_view text) {
    if (text.starts_with('+')) {
        text.remove_prefix(1);
        if (text.starts_with('-')) {
            return std::unexpected(Error("unexpected `-`"));
        }
    }

    if (text.empty()) {
        return std::unexpected(Error("missing integer"));
    }

    T value = 0;

    const auto [ptr, ec] =
        std::from_chars(text.data(), text.data() + text.size(), value);

    if (ec != std::errc{}) {
        return std::unexpected(std::make_error_code(ec).message());
    }

    if (ptr != text.data() + text.size()) {
        return std::unexpected(Error("extra characters found"));
    }

    return value;
}

std::expected<Coord, Error> parseCoord(const std::string_view coord) {
    auto comma = coord.find(',');
    if (comma == std::string_view::npos) {
        return std::unexpected(Error("no comma found"));
    }
    if (comma == coord.length() - 1) {
        return std::unexpected(Error("no second value"));
    }

    const auto firstStr = coord.substr(0, comma);
    auto first = parseInt<std::int64_t>(firstStr);
    if (!first) {
        return std::unexpected(
            std::move(first.error())
                .context(std::format("failed to parse `{}`", firstStr)));
    }

    const auto secondStr = coord.substr(comma + 1);
    auto second = parseInt<std::int64_t>(secondStr);
    if (!second) {
        return std::unexpected(
            std::move(second.error())
                .context(std::format("failed to parse `{}`", secondStr)));
    }

    return Coord(*first, *second);
}

struct StringHash {
    using is_transparent = void;

    std::size_t operator()(std::string_view str) const {
        return std::hash<std::string_view>{}(str);
    }

    std::size_t operator()(const std::string &str) const {
        return std::hash<std::string>{}(str);
    }
};

z3::expr makeFreshConst(z3::context &ctx, const z3::sort &s) {
    Z3_ast ast = Z3_mk_fresh_const(ctx, "", s);
    ctx.check_error();
    return {ctx, ast};
}
} // namespace

struct Instructions::Impl {
    z3::context ctx;
    std::unordered_map<std::string, std::pair<z3::expr, z3::expr>, StringHash,
                       std::equal_to<>>
        vars;
    z3::solver solver;
    z3::model model;

    Impl() : solver(ctx), model(ctx) {}

    std::optional<Coord> findValue(std::string_view name) const {
        auto it = vars.find(name);
        if (it == vars.end()) {
            return std::nullopt;
        }

        auto [xExpr, yExpr] = it->second;
        auto xVal = model.eval(xExpr);
        auto yVal = model.eval(yExpr);

        std::int64_t x = 0;
        std::int64_t y = 0;

        if (!xVal.is_numeral() || !yVal.is_numeral() ||
            !xVal.is_numeral_i64(x) || !yVal.is_numeral_i64(y)) {
            return std::nullopt;
        }

        return Coord(x, y);
    }
};

std::expected<Instructions, Error> readInput(std::istream &input) {
    using namespace std::string_view_literals;

    auto impl = std::make_unique<Instructions::Impl>();
    auto &ctx = impl->ctx;
    auto &solver = impl->solver;
    auto &vars = impl->vars;

    auto getVar = [&](std::string_view name) {
        auto it = vars.find(name);
        if (it == vars.end()) {
            auto xExpr = makeFreshConst(ctx, ctx.real_sort());
            auto yExpr = makeFreshConst(ctx, ctx.real_sort());

            return vars
                .emplace(Id(name),
                         std::pair(std::move(xExpr), std::move(yExpr)))
                .first->second;
        }
        return it->second;
    };

    std::string lineBuf;
    std::size_t no = 1;
    while (std::getline(input, lineBuf)) {
        std::string_view line(lineBuf);
        while (!line.empty() && std::isspace(static_cast<unsigned char>(line.front())) != 0) {
            line.remove_prefix(1);
        }
        while (!line.empty() && std::isspace(static_cast<unsigned char>(line.back())) != 0) {
            line.remove_suffix(1);
        }

        const auto breakPos = line.find(' ');
        if (breakPos == std::string_view::npos) {
            return std::unexpected(std::format("no space on line {}", no));
        }

        const auto name = line.substr(0, breakPos);
        line.remove_prefix(name.length());

        constexpr std::string_view kIsStr = " is "sv;
        if (!line.starts_with(kIsStr)) {
            return std::unexpected(
                std::format("malformed input on line {}", no));
        }
        line.remove_prefix(kIsStr.length());

        constexpr std::string_view atStr = "at "sv;
        constexpr std::string_view betweenStr = "between "sv;
        if (line.starts_with(atStr)) {
            line.remove_prefix(atStr.length());
            auto coordRes = parseCoord(line);
            if (!coordRes) {
                return std::unexpected(
                    std::move(coordRes.error())
                        .context(std::format("failed to parse `{}` on line {}",
                                             line, no)));
            }

            const auto [xExpr, yExpr] = getVar(name);
            solver.add(xExpr == ctx.int_val(coordRes->x));
            solver.add(yExpr == ctx.int_val(coordRes->y));
        } else if (line.starts_with(betweenStr)) {
            line.remove_prefix(betweenStr.length());
            const auto space = line.find(' ');
            if (space == std::string_view::npos) {
                return std::unexpected(
                    std::format("expected space on line {}", no));
            }

            const auto a = line.substr(0, space);
            line.remove_prefix(a.length());

            constexpr std::string_view andStr = " and ";
            if (!line.starts_with(andStr)) {
                return std::unexpected(
                    std::format("expected `and` on line {}", no));
            }
            line.remove_prefix(andStr.length());

            if (line.contains(' ')) {
                return std::unexpected(
                    std::format("trailing characters on line {}", no));
            }

            const auto [nameX, nameY] = getVar(name);
            const auto [aX, aY] = getVar(a);
            const auto [bX, bY] = getVar(line);
            solver.add(2 * nameX == aX + bX);
            solver.add(2 * nameY == aY + bY);
        } else {
            const auto space = line.find(' ');
            if (space == std::string_view::npos) {
                return std::unexpected(
                    std::format("expected space on line {}", no));
            }

            const auto coordStr = line.substr(0, space);
            line.remove_prefix(coordStr.length());
            auto coordRes = parseCoord(coordStr);
            if (!coordRes) {
                return std::unexpected(
                    std::move(coordRes.error())
                        .context(std::format("failed to parse `{}` on line {}",
                                             line, no)));
            }

            constexpr std::string_view fromStr = " from ";
            if (!line.starts_with(fromStr)) {
                return std::unexpected(
                    std::format("expected `from` on line {}", no));
            }
            line.remove_prefix(fromStr.length());

            if (line.contains(' ')) {
                return std::unexpected(
                    std::format("trailing characters on line {}", no));
            }

            const auto [nameX, nameY] = getVar(name);
            const auto [fromX, fromY] = getVar(line);
            solver.add(nameX == fromX + ctx.int_val(coordRes->x));
            solver.add(nameY == fromY + ctx.int_val(coordRes->y));
        }

        no++;
    }

    if (!input.eof()) {
        return std::unexpected(std::format("failed to read line {}", no));
    }

    if (solver.check() != z3::sat) {
        return std::unexpected(Error("unsatisfiable model"));
    }

    impl->model = solver.get_model();
    return Instructions(std::move(impl));
}

std::optional<Coord> Instructions::findValue(std::string_view name) const {
    return mImpl->findValue(name);
}

Instructions::~Instructions() = default;

Instructions::Instructions(Instructions &&) noexcept = default;
Instructions &Instructions::operator=(Instructions &&) noexcept = default;

Instructions::Instructions(std::unique_ptr<Impl> &&impl)
    : mImpl(std::move(impl)) {}
