use std::{fmt::Display, io::BufRead, str::FromStr};

use anyhow::{Context, Result, anyhow};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum Color {
    Red,
    Orange,
    Yellow,
    Green,
    Blue,
    Violet,
}

impl Display for Color {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "{}", char::from(*self))
    }
}

impl From<Color> for char {
    fn from(value: Color) -> char {
        match value {
            Color::Red => 'r',
            Color::Orange => 'o',
            Color::Yellow => 'y',
            Color::Green => 'g',
            Color::Blue => 'b',
            Color::Violet => 'v',
        }
    }
}

impl TryFrom<char> for Color {
    type Error = anyhow::Error;

    fn try_from(value: char) -> Result<Self, Self::Error> {
        match value {
            'r' => Ok(Color::Red),
            'o' => Ok(Color::Orange),
            'y' => Ok(Color::Yellow),
            'g' => Ok(Color::Green),
            'b' => Ok(Color::Blue),
            'v' => Ok(Color::Violet),
            _ => Err(anyhow!("unrecognized character")),
        }
    }
}

#[derive(Debug)]
pub struct Barcode(Vec<Option<Color>>);

impl Barcode {
    pub fn get_min_instruction(&self) -> Instruction {
        let mut buf = Vec::new();

        'lengths: for len in 1..=self.0.len() {
            let (prefix, remainder) = self.0.split_at(len);
            buf.clear();
            buf.extend_from_slice(prefix);

            for block in remainder.chunks(len) {
                for (instr, &val) in buf.iter_mut().zip(block) {
                    let Some(val) = val else {
                        continue;
                    };
                    if let Some(instr) = *instr
                        && instr != val
                    {
                        continue 'lengths;
                    }
                    *instr = Some(val);
                }
            }

            return Instruction(buf);
        }

        Instruction(Vec::new())
    }
}

impl FromStr for Barcode {
    type Err = anyhow::Error;

    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let mut buf = Vec::with_capacity(s.len());

        for ch in s.chars() {
            if ch == '?' {
                buf.push(None);
            } else {
                buf.push(Some(
                    ch.try_into()
                        .with_context(|| format!("unknown character `{}`", ch))?,
                ))
            }
        }

        Ok(Barcode(buf))
    }
}

#[derive(Debug, PartialEq, Eq)]
pub struct Instruction(Vec<Option<Color>>);

impl Display for Instruction {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        for v in &self.0 {
            match v {
                Some(color) => write!(f, "{}", color)?,
                None => write!(f, "?")?,
            }
        }

        Ok(())
    }
}

impl Instruction {
    pub const fn len(&self) -> usize {
        self.0.len()
    }
}

pub fn read_input(input: impl BufRead) -> Result<Vec<Barcode>> {
    input
        .lines()
        .enumerate()
        .map(|(idx, line)| {
            let no = idx + 1;
            let line = line.with_context(|| format!("failed to read line {}", no))?;
            line.trim()
                .parse()
                .with_context(|| format!("failed to parse line {}", no))
        })
        .collect()
}

pub fn combine_barcodes(codes: &[Barcode]) -> Barcode {
    Barcode(
        codes
            .iter()
            .flat_map(|code| code.0.iter().copied())
            .collect(),
    )
}

#[cfg(test)]
mod tests {
    use std::io::Cursor;

    use super::*;

    use anyhow::{Context, Result};

    #[test]
    fn sample_input_p1() -> Result<()> {
        let barcodes = read_input(Cursor::new(
            "\
rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???",
        ))
        .context("failed to read sample input")?;
        let instructions: Vec<_> = barcodes
            .iter()
            .map(|code| code.get_min_instruction())
            .collect();
        assert_eq!(instructions[0].to_string(), "rgb");
        assert_eq!(instructions[1].to_string(), "vr");
        assert_eq!(instructions[2].to_string(), "o?yv?");
        assert_eq!(instructions[3].to_string(), "?vbg");
        assert_eq!(instructions[4].to_string(), "b");
        assert_eq!(instructions[5].to_string(), "?");
        Ok(())
    }

    #[test]
    fn sample_input_p2() -> Result<()> {
        let barcodes = read_input(Cursor::new(
            "\
rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r",
        ))
        .context("failed to read sample input")?;
        let barcode = combine_barcodes(&barcodes);
        let instruction = barcode.get_min_instruction();
        assert_eq!(instruction.to_string(), "rrovbrgog?yy?vro");
        Ok(())
    }
}
