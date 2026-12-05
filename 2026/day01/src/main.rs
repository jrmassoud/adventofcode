mod day1;

use std::{env, fs::File, io::BufReader};

use anyhow::{Context, Result, bail};

fn main() -> Result<()> {
    let mut args = env::args_os();
    let program_name = args.next().context("No program name")?;
    let input_file = match args.next() {
        Some(v) => v,
        None => {
            eprintln!("Usage: {} <input file>", program_name.display());
            bail!("No input file provided");
        }
    };

    let input_reader = BufReader::new(
        File::open(&input_file)
            .with_context(|| format!("Failed to open `{}` for reading", input_file.display()))?,
    );
    let frequencies = day1::read_input(input_reader)
        .with_context(|| format!("Failed to read `{}`", input_file.display()))?;

    println!("=== Part 1 ===");
    let most_freq = frequencies
        .get_three_most_frequent()
        .context("No three most frequent IDs were found")?;
    let most_freq_prod: i128 = most_freq.iter().map(|&x| x as i128).product();
    println!("Part 1: {most_freq_prod}");
    println!();

    println!("=== Part 2 ===");
    let least_freq = frequencies
        .get_three_least_frequent()
        .context("No three least frequent IDs were found")?;
    let least_freq_prod: i128 = least_freq.iter().map(|&x| x as i128).product();
    println!("Part 2: {least_freq_prod}");

    Ok(())
}
