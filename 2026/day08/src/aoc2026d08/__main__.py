import sys

from . import day8


def main() -> None:
    if len(sys.argv) < 2:
        print(f"Usaage: {sys.argv[0]} <input file>", file=sys.stderr)
        raise SystemExit(1)

    try:
        with open(sys.argv[1]) as file:
            generator, start, length = day8.read_input(file)
    except FileNotFoundError:
        print(f"Error: file {sys.argv[1]} not found", file=sys.stderr)
        raise SystemExit(1)
    except PermissionError:
        print(
            f"Error: you do not have permission to open {sys.argv[1]}", file=sys.stderr
        )
        raise SystemExit(1)
    except OSError as e:
        print(f"Error: failed to read from {sys.argv[1]}: {e}", file=sys.stderr)
        raise SystemExit(1)
    except RuntimeError as e:
        print(f"Error: failed to parse {sys.argv[1]}: {e}")
        raise SystemExit(1)

    print("=== Part 1 ===")
    password = generator.get_password(start, length)
    print(f"Password: {password}")
    print()

    print("=== Part 2 ===")
    password = generator.get_password(start + day8.START_ADDITION, length)
    print(f"Password: {password}")


if __name__ == "__main__":
    main()
