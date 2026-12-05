use std::{cmp::Ordering, collections::HashMap, io::BufRead};

use anyhow::{Context, Result};

pub struct IdFrequencies {
    map: HashMap<i64, usize>,
}

impl IdFrequencies {
    fn get_three_frequent<const MOST: bool>(&self) -> Option<[i64; 3]> {
        let mut iter = self.map.iter().map(|(&k, &v)| (k, v));
        let mut first_three = [iter.next()?, iter.next()?, iter.next()?];
        let cmp = |a: usize, b: usize| {
            if MOST { b.cmp(&a) } else { a.cmp(&b) }
        };
        first_three.sort_unstable_by(|a, b| cmp(a.1, b.1));
        let best_three = iter.fold(first_three, |mut acc, (k, v)| {
            if cmp(v, acc[0].1) == Ordering::Less {
                acc[2] = acc[1];
                acc[1] = acc[0];
                acc[0] = (k, v);
            } else if cmp(v, acc[1].1) == Ordering::Less {
                acc[2] = acc[1];
                acc[1] = (k, v);
            } else if cmp(v, acc[2].1) == Ordering::Less {
                acc[2] = (k, v);
            }
            acc
        });
        Some(best_three.map(|(v, _)| v))
    }

    #[inline(always)]
    pub fn get_three_most_frequent(&self) -> Option<[i64; 3]> {
        self.get_three_frequent::<true>()
    }

    #[inline(always)]
    pub fn get_three_least_frequent(&self) -> Option<[i64; 3]> {
        self.get_three_frequent::<false>()
    }
}

pub fn read_input(input: impl BufRead) -> Result<IdFrequencies> {
    let mut map = HashMap::new();
    for (idx, line) in input.lines().enumerate() {
        let no = idx + 1;
        let line = line.with_context(|| format!("Failed to read line {no}"))?;
        let k = line
            .trim()
            .parse()
            .with_context(|| format!("Failed to parse `{line}` on line {no}"))?;
        map.entry(k).and_modify(|v| *v += 1).or_insert(1usize);
    }

    Ok(IdFrequencies { map })
}

#[cfg(test)]
mod tests {
    use std::io::Cursor;

    use anyhow::Result;

    use super::*;

    const SAMPLE_INPUT: &str = "\
57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76";

    #[test]
    fn sample_input() -> Result<()> {
        let input = Cursor::new(SAMPLE_INPUT);
        let list = read_input(input)?;
        let mut freq = list
            .get_three_most_frequent()
            .context("Three most frequent not found")?;
        freq.sort_unstable();
        assert_eq!(freq, [43, 57, 76]);

        let mut freq = list
            .get_three_least_frequent()
            .context("Three least frequent not found")?;
        freq.sort_unstable();
        assert_eq!(freq, [45, 55, 78]);
        Ok(())
    }
}
