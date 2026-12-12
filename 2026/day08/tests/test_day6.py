from aoc2026d08 import day8


def test_sample_input() -> None:
    sample_input = ["Seed: abcde", "Password start: 60", "Password length: 8"]

    generator, start, length = day8.read_input(sample_input)

    assert generator.get_password(1, 5) == "abcde"
    assert generator.get_password(1, 6) == "abcdea"
    assert generator.get_password(1, 8) == "abcdeacb"
    assert generator.get_password(1, 11) == "abcdeacbedc"
    assert generator.get_password(1, 15) == "abcdeacbedccaed"
    assert generator.get_password(start, length) == "dceacbed"
    assert generator.get_password(start + day8.START_ADDITION, length) == "edebcaac"
