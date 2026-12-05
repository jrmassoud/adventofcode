use std::{io::BufRead, iter};

use anyhow::{Context, Result, bail};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum Tile {
    Empty,
    Tree,
}

#[derive(Debug)]
pub struct Map {
    tiles: Vec<Tile>,
    width: usize,
}

impl Map {
    const fn height(&self) -> usize {
        self.tiles.len() / self.width
    }

    pub fn count_grid_aligned_squares(&self) -> usize {
        let mut count = 0;

        for y1 in 0..self.height() {
            for x1 in 0..self.width {
                if self.tiles[x1 + y1 * self.width] == Tile::Empty {
                    continue;
                }
                for x2 in (x1 + 1)..self.width {
                    if self.tiles[x2 + y1 * self.width] == Tile::Empty {
                        continue;
                    }
                    let y2 = y1 + (x2 - x1);
                    if y2 >= self.height() {
                        continue;
                    }
                    if self.tiles[x1 + y2 * self.width] == Tile::Tree
                        && self.tiles[x2 + y2 * self.width] == Tile::Tree
                    {
                        count += 1;
                    }
                }
            }
        }

        count
    }

    pub fn count_squares(&self) -> usize {
        let mut count = 0;

        for y1 in 0..self.height() {
            for x1 in 0..self.width {
                if self.tiles[x1 + y1 * self.width] == Tile::Empty {
                    continue;
                }
                for x2 in (x1 + 1)..self.width {
                    for y2 in y1..self.height() {
                        if self.tiles[x2 + y2 * self.width] == Tile::Empty {
                            continue;
                        }

                        let run = x2 - x1;
                        let rise = y2 - y1;

                        if rise > x1 || y2 + run >= self.height() {
                            continue;
                        }

                        if self.tiles[(x1 - rise) + (y1 + run) * self.width] == Tile::Tree
                            && self.tiles[(x2 - rise) + (y2 + run) * self.width] == Tile::Tree
                        {
                            count += 1;
                        }
                    }
                }
            }
        }

        count
    }
}

pub fn read_input(input: impl BufRead) -> Result<Map> {
    let mut lines = input.lines();
    let Some(first) = lines.next().transpose().context("Failed to read line 1")? else {
        return Ok(Map {
            tiles: vec![],
            width: 0,
        });
    };
    let width = first.trim().len();

    let tiles = iter::once(Ok(first)).chain(lines).enumerate().try_fold(
        Vec::new(),
        |mut acc, (idx, line)| {
            let no = idx + 1;
            let line = line.with_context(|| format!("Failed to read line {}", no))?;
            let line = line.trim();
            if line.len() != width {
                bail!(
                    "Line {} was of width {}; expected {}",
                    no,
                    line.len(),
                    width
                );
            }

            for ch in line.chars() {
                match ch {
                    '.' => acc.push(Tile::Empty),
                    '#' => acc.push(Tile::Tree),
                    _ => bail!("Unrecognized character `{}` on line {}", ch, no),
                }
            }

            Ok(acc)
        },
    )?;

    Ok(Map { tiles, width })
}

#[cfg(test)]
mod tests {
    use std::io::Cursor;

    use super::*;

    use anyhow::{Context, Result};

    const GRID_ALIGNED_SAMPLES: [(&str, usize); 10] = [
        (
            "\
#...#
.....
.....
.....
#...#",
            1,
        ),
        (
            "\
.#..#
.....
.....
.#..#
.....",
            1,
        ),
        (
            "\
.....
.....
.##..
.##..
.....",
            1,
        ),
        (
            "\
#.###
.##.#
##.##
.#.#.
.##.#",
            1,
        ),
        (
            "\
#..#
.##.
.##.
#..#",
            2,
        ),
        (
            "\
#...#
.....
..#.#
.....
#.#.#",
            2,
        ),
        (
            "\
#...#..
.......
..#...#
.......
#...#..
.......
..#...#",
            2,
        ),
        (
            "\
.##..
.##.#
.....
#.##.
..##.",
            2,
        ),
        (
            "\
#.#.#
.....
#.#.#
.....
#.#.#",
            5,
        ),
        (
            "\
#####
#####
#####
#####
#####",
            30,
        ),
    ];

    const GEN_SAMPLES: [(&str, usize); 8] = [
        (
            "\
#...#
.....
.....
.....
#...#",
            1,
        ),
        (
            "\
.#...
....#
.....
#....
...#.",
            1,
        ),
        (
            "\
..#..
.....
#...#
.....
..#..",
            1,
        ),
        (
            "\
....#..
.......
#......
.......
......#
.......
..#....",
            1,
        ),
        (
            "\
#..#..#
.......
.......
#..#..#
.......
.......
#..#..#",
            6,
        ),
        (
            "\
..#....
....#..
.#....#
...#...
#....#.
..#....
....#..",
            6,
        ),
        (
            "\
#.###
.##.#
##.##
.#.#.
.##.#",
            5,
        ),
        (
            "\
#######
#######
#######
#######
#######
#######
#######",
            196,
        ),
    ];

    #[test]
    fn grid_aligned() -> Result<()> {
        for (index, (input, expected)) in GRID_ALIGNED_SAMPLES.iter().copied().enumerate() {
            let case = index + 1;
            let map = read_input(Cursor::new(input))
                .with_context(|| format!("Failed to read case {case}:\n{input}"))?;

            assert_eq!(
                map.count_grid_aligned_squares(),
                expected,
                "Wrong square count in case {case}:\n{input}",
            );
        }

        Ok(())
    }

    #[test]
    fn general_squares() -> Result<()> {
        for (index, (input, expected)) in GEN_SAMPLES.iter().copied().enumerate() {
            let case = index + 1;
            let map = read_input(Cursor::new(input))
                .with_context(|| format!("Failed to read case {case}:\n{input}"))?;

            assert_eq!(
                map.count_squares(),
                expected,
                "Wrong square count in case {case}:\n{input}",
            );
        }

        Ok(())
    }
}
