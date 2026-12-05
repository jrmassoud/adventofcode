use std::{cmp::Reverse, io::BufRead};

use anyhow::{Context, Result, bail};

const CYCLE_LEN: usize = 6;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum Color {
    Red,
    Orange,
    Yellow,
    Green,
    Blue,
    Violet,
}

impl Color {
    fn dist(self, to: Color) -> usize {
        if self == to {
            CYCLE_LEN
        } else {
            ((to as usize) + CYCLE_LEN - (self as usize)) % CYCLE_LEN
        }
    }
}

#[derive(Debug, Clone)]
pub struct Program {
    instructions: Vec<Color>,
}

impl Program {
    pub fn distance_travelled(&self) -> usize {
        let mut total = 0;
        let mut current = Color::Red;

        for &color in &self.instructions {
            total += current.dist(color);
            current = color;
        }

        total
    }

    pub fn rearrange(&mut self) {
        self.instructions
            .sort_by_key(|&c| Reverse(Color::Red.dist(c)))
    }
}

pub fn read_input(input: impl BufRead) -> Result<Program> {
    let instructions = input
        .bytes()
        .filter(|b| b.as_ref().is_ok_and(|ch| !ch.is_ascii_whitespace()))
        .map(|b| {
            let ch = b.context("Failed to read input")?;
            match ch {
                b'r' => Ok(Color::Red),
                b'o' => Ok(Color::Orange),
                b'y' => Ok(Color::Yellow),
                b'g' => Ok(Color::Green),
                b'b' => Ok(Color::Blue),
                b'v' => Ok(Color::Violet),
                _ => bail!("Unrecognized character `{}`", ch as char),
            }
        })
        .collect::<Result<_>>()?;

    Ok(Program { instructions })
}

#[cfg(test)]
mod tests {
    use std::io::Cursor;

    use super::*;

    use anyhow::Result;

    const SAMPLE_INPUT_P1: &str = "obbvb";
    const SAMPLE_INPUTS_P2: &[(&str, usize)] = &[
        ("rybryb", 32),
        ("vrvbvg", 33),
        ("groovyyoyo", 55),
        ("roygbvroygbvroygbv", 103),
    ];

    #[test]
    fn sample_input() -> Result<()> {
        let program = read_input(Cursor::new(SAMPLE_INPUT_P1)).context("Failed to read input")?;

        let dist = program.distance_travelled();
        assert_eq!(dist, 16, "Part 1");

        for (input, d) in SAMPLE_INPUTS_P2 {
            let mut program = read_input(Cursor::new(input)).context("Failed to read input")?;
            program.rearrange();
            let dist = program.distance_travelled();
            assert_eq!(dist, *d, "Part 2 ({})", input);
        }

        Ok(())
    }
}
