#include "day9.hpp"
#include <catch2/catch_test_macros.hpp>
#include <spanstream>

TEST_CASE("Print cost") {
    using namespace std::string_view_literals;

    std::ispanstream input1("F-7#F7\n"
                            "L.....\n"
                            "F..JF.\n"
                            "L..7..\n"
                            "F.....\n"
                            "L-J#LJ"sv);
    Board board1 = readInput(input1);
    {
        INFO(std::format("Board 1:\n{}", board1.toString()));
        REQUIRE(board1.getPrintCost() == 290521);
    }

    std::ispanstream input2("F-7\n"
                            "|#|\n"
                            "L-J"sv);
    Board board2 = readInput(input2);
    {
        INFO(std::format("Board 2:\n{}", board2.toString()));
        REQUIRE(board2.getPrintCost() == 50104);
    }

    std::ispanstream input3("F7F-.....7\n"
                            "|||F..|L..\n"
                            "..||FJL-..\n"
                            "...LJF-..J\n"
                            "L..7#L..-7\n"
                            "F..JF-.F7|\n"
                            "|F7#L..|||\n"
                            "|||F...JLJ\n"
                            "||||..---7\n"
                            "LJLJL----J"sv);
    Board board3 = readInput(input3);
    {
        INFO(std::format("Board 3:\n{}", board3.toString()));
        REQUIRE(board3.getPrintCost() == 1853455);
    }
}

TEST_CASE("Fill certain components") {
    using namespace std::string_view_literals;

    std::ispanstream input1("...#..\n"
                            "......\n"
                            "F...F.\n"
                            "L..7..\n"
                            "......\n"
                            "...#.."sv);
    Board board1 = readInput(input1);
    board1.fillCertain();
    REQUIRE(board1.toString() == "F-7#F7\n"
                                 "L.....\n"
                                 "F..JF.\n"
                                 "L..7..\n"
                                 "F.....\n"
                                 "L-J#LJ"sv);

    std::ispanstream input2("F-7\n"
                            "|#|\n"
                            "L-J"sv);
    Board board2 = readInput(input2);
    board2.fillCertain();
    REQUIRE(board2.toString() == "F-7\n"
                                 "|#|\n"
                                 "L-J"sv);

    std::ispanstream input3("..........\n"
                            ".|.F..|...\n"
                            "..|....-..\n"
                            "...L.F-..J\n"
                            "L...#...-.\n"
                            ".....-...|\n"
                            "..7#L..|..\n"
                            "|.........\n"
                            "..||..-.-.\n"
                            ".........."sv);
    Board board3 = readInput(input3);
    board3.fillCertain();
    REQUIRE(board3.toString() == "F7F-.....7\n"
                                 "|||F..|L..\n"
                                 "..||FJL-..\n"
                                 "...LJF-..J\n"
                                 "L..7#L..-7\n"
                                 "F..JF-.F7|\n"
                                 "|F7#L..|||\n"
                                 "|||F...JLJ\n"
                                 "||||..---7\n"
                                 "LJLJL----J"sv);
}

TEST_CASE("Fill loop components") {
    using namespace std::string_view_literals;

    std::ispanstream input1("...#..\n"
                            "......\n"
                            "F...F.\n"
                            "L..7..\n"
                            "......\n"
                            "...#.."sv);
    Board board1 = readInput(input1);
    board1.fillLoop();
    REQUIRE(board1.toString() == "F-7#F7\n"
                                 "L7|FJ|\n"
                                 "FJLJFJ\n"
                                 "L7F7L7\n"
                                 "FJ|L7|\n"
                                 "L-J#LJ"sv);

    std::ispanstream input2("F-7\n"
                            "|#|\n"
                            "L-J"sv);
    Board board2 = readInput(input2);
    board2.fillLoop();
    REQUIRE(board2.toString() == "F-7\n"
                                 "|#|\n"
                                 "L-J"sv);

    std::ispanstream input3("..........\n"
                            ".|.F..|...\n"
                            "..|....-..\n"
                            "...L.F-..J\n"
                            "L...#...-.\n"
                            ".....-...|\n"
                            "..7#L..|..\n"
                            "|.........\n"
                            "..||..-.-.\n"
                            ".........."sv);
    Board board3 = readInput(input3);
    board3.fillLoop();
    REQUIRE(board3.toString() == "F7F-7F7F-7\n"
                                 "|||FJ||L7|\n"
                                 "||||FJL-J|\n"
                                 "|LJLJF---J\n"
                                 "L--7#L---7\n"
                                 "F--JF-7F7|\n"
                                 "|F7#L7||||\n"
                                 "|||F7|LJLJ\n"
                                 "|||||L---7\n"
                                 "LJLJL----J"sv);
}
