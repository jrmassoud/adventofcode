use std::{
    collections::{HashSet, VecDeque}, num::NonZeroU64, str::FromStr,
};

use anyhow::{Context, bail};

const MAX_DEPTH: usize = 3;
const DISPLAY_LIMIT: u64 = 10_000;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Button {
    Append(u8),
    Mul(u64),
    Div(NonZeroU64),
    Replace(u8, u8),
    Oct,
    Backspace,
}

impl FromStr for Button {
    type Err = anyhow::Error;

    fn from_str(s: &str) -> Result<Self, Self::Err> {
        let s = s
            .strip_prefix('[')
            .and_then(|s| s.strip_suffix(']'))
            .context("incorrect format")?;

        if s == "oct" {
            return Ok(Button::Oct);
        }
        if s == "bksp" {
            return Ok(Button::Backspace);
        }

        if let Some(s) = s.strip_prefix('*') {
            return Ok(Button::Mul(s.parse()?));
        }

        if let Some(s) = s.strip_prefix('/') {
            return Ok(Button::Div(s.parse()?));
        }

        if let Some((a, b)) = s.split_once("->") {
            let a = a.parse()?;
            let b = b.parse()?;

            if a > 9 || b > 9 {
                bail!("replacement values must be single-digit");
            }

            return Ok(Button::Replace(a, b));
        }

        let v = s.parse()?;
        if v > 9 {
            bail!("appending value must be single-digit");
        }
        Ok(Button::Append(v))
    }
}

impl Button {
    pub fn apply(self, val: u64) -> u64 {
        match self {
            Button::Append(a) => val * 10 + (a as u64),
            Button::Mul(a) => val * a,
            Button::Div(a) => val / a,
            Button::Replace(a, b) => {
                let a = a.to_string();
                let b = b.to_string();
                let val = val.to_string().replace(&a, &b);
                val.parse().expect("replacing numbers with numbers")
            }
            Button::Oct => {
                let val = format!("{val:o}");
                val.parse().expect("parsing octal as decimal")
            }
            Button::Backspace => val / 10,
        }
    }
}

pub fn get_accessible_numbers(buttons: &[Button]) -> HashSet<u64> {
    let mut queue = VecDeque::from([(0, 0)]);
    let mut accessible = HashSet::from([0]);

    while let Some((val, depth)) = queue.pop_front() {
        for button in buttons {
            let next = button.apply(val);
            if accessible.insert(next) && depth + 1 < MAX_DEPTH {
                queue.push_back((next, depth + 1));
            }
        }
    }

    accessible
}

pub fn get_accessible_numbers_unlimited(buttons: &[Button]) -> HashSet<u64> {
    let mut queue = VecDeque::from([0]);
    let mut accessible = HashSet::from([0]);

    while let Some(val) = queue.pop_front() {
        for button in buttons {
            let next = button.apply(val);
            if next < DISPLAY_LIMIT && accessible.insert(next) {
                queue.push_back(next);
            }
        }
    }

    accessible
}

#[cfg(test)]
mod tests {
    use anyhow::{Context, Result};

    use super::*;

    #[test]
    fn sample_input() -> Result<()> {
        let buttons: Vec<Button> = "[9] [*9] [/2] [1->9] [oct] [bksp]"
            .split_whitespace()
            .map(|button| {
                button
                    .parse()
                    .with_context(|| format!("invalid button `{}`", button))
            })
            .collect::<Result<_>>()
            .context("failed to parse sample input")?;
        assert_eq!(
            &buttons,
            &[
                Button::Append(9),
                Button::Mul(9),
                Button::Div(NonZeroU64::new(2).unwrap()),
                Button::Replace(1, 9),
                Button::Oct,
                Button::Backspace
            ]
        );

        let accessible_numbers = get_accessible_numbers(&buttons);
        let mut accessible_numbers: Vec<_> = accessible_numbers.into_iter().collect();
        accessible_numbers.sort();
        assert_eq!(
            &accessible_numbers,
            &[
                0, 1, 2, 4, 5, 8, 9, 11, 13, 36, 40, 49, 81, 89, 99, 119, 121, 143, 729, 819, 891,
                999
            ]
        );

        let accessible_numbers = get_accessible_numbers_unlimited(&buttons);
        let sum: u64 = accessible_numbers.iter().sum();
        assert_eq!(sum, 35332647);

        Ok(())
    }
}
