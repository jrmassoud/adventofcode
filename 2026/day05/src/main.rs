mod day5;

use std::{env, fs};

use anyhow::{Context, Result, bail};

use crate::day5::Button;

fn main() -> Result<()> {
    let mut args = env::args_os();
    let program_name = args.next().unwrap_or_else(|| "<program name>".into());
    let Some(input_name) = args.next() else {
        eprintln!("Usage: {} <input file>", program_name.display());
        bail!("no input provided");
    };
    let input = fs::read_to_string(&input_name)
        .with_context(|| format!("failed to read `{}`", input_name.display()))?;

    let buttons: Vec<Button> = input
        .split_whitespace()
        .map(|button| {
            button
                .parse()
                .with_context(|| format!("invalid button `{}`", button))
        })
        .collect::<Result<_>>()
        .with_context(|| format!("failed to parse file `{}`", input_name.display()))?;

    println!("=== Part 1 ===");
    let accessible = day5::get_accessible_numbers(&buttons);
    let sum: u64 = accessible.iter().sum();
    println!("Sum: {sum}");
    println!();

    println!("=== Part 2 ===");
    let accessible = day5::get_accessible_numbers_unlimited(&buttons);
    let sum: u64 = accessible.iter().sum();
    println!("Sum: {sum}");

    Ok(())
}
