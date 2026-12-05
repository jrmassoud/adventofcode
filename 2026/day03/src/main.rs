mod day3;

use std::{env, ffi::OsString, fs::File, io::BufReader};

use anyhow::{Context, Result, bail};

fn main() -> Result<()> {
    let mut args = env::args_os();
    let program_name = args
        .next()
        .unwrap_or_else(|| OsString::from("<program name>"));
    let input_name = match args.next() {
        Some(v) => v,
        None => {
            eprintln!("Usage: {} <input file>", program_name.display());
            bail!("No input provided");
        }
    };

    let input_file = BufReader::new(
        File::open(&input_name)
            .with_context(|| format!("Failed to open `{}`", input_name.display()))?,
    );
    let map = day3::read_input(input_file)
        .with_context(|| format!("Failed to read `{}`", input_name.display()))?;

    println!("=== Part 1 ===");
    let square_count = map.count_grid_aligned_squares();
    println!("Count: {}", square_count);
    println!();

    println!("=== Part 2 ===");
    let square_count = map.count_squares();
    println!("Count: {}", square_count);

    Ok(())
}
