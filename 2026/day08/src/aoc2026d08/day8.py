from typing import Iterable, Final
import math

START_ADDITION: Final[int] = 100_000_000_000_000


class PasswordGenerator:
    _seed: str

    def __init__(self, seed: str) -> None:
        self._seed = seed

    def get_password_char(self, idx: int) -> str:
        if idx <= 0:
            raise IndexError

        while idx > len(self._seed):
            step_num = math.ceil(math.sqrt(8 * (idx - len(self._seed)) + 1) / 2 - 1 / 2)
            len_after_step = step_num * (step_num + 1) // 2 + len(self._seed)
            idx = step_num + (len_after_step - (idx))

        return self._seed[idx - 1]

    def get_password(self, start: int, length: int) -> str:
        password = ""

        for idx in range(start, start + length):
            password += self.get_password_char(idx)

        return password


def read_input(input: Iterable[str]) -> tuple[PasswordGenerator, int, int]:
    seed_prefix: Final = "Seed: "
    start_prefix: Final = "Password start: "
    length_prefix: Final = "Password length: "

    seed = None
    start = None
    length = None

    no = 1
    for line in input:
        line = line.strip()
        if line.startswith(seed_prefix):
            seed = line[len(seed_prefix) :]
        elif line.startswith(start_prefix):
            start_str = line[len(start_prefix) :]
            try:
                start = int(start_str)
            except ValueError:
                raise RuntimeError(f"failed to parse start `{start_str}` on line {no}")
        elif line.startswith(length_prefix):
            length_str = line[len(length_prefix) :]
            try:
                length = int(length_str)
            except ValueError:
                raise RuntimeError(
                    f"failed to parse length `{length_str}` on line {no}"
                )
        else:
            raise RuntimeError(f"failed to parse line {no}")

        no += 1

    if seed is None:
        raise RuntimeError("no seed provided")
    if start is None:
        raise RuntimeError("no start provided")
    if length is None:
        raise RuntimeError("no length provided")

    return PasswordGenerator(seed), start, length
