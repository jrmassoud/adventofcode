mod day2;

use std::{env, ffi::OsString, fs::File, io::BufReader};

use anyhow::{Context, Result, bail};

fn main() -> Result<()> {
    let mut args = env::args_os();
    let program_name = args
        .next()
        .unwrap_or_else(|| OsString::from("<program name>"));
    let input_fname = match args.next() {
        Some(v) => v,
        None => {
            eprintln!("Usage: {} <input file>", program_name.display());
            bail!("No input provided");
        }
    };

    let input_reader = BufReader::new(
        File::open(&input_fname)
            .with_context(|| format!("Failed to open `{}`", input_fname.display()))?,
    );
    let mut program = day2::read_input(input_reader)
        .with_context(|| format!("Failed to read `{}`", input_fname.display()))?;

    println!("=== Part 1 ===");
    let dist = program.distance_travelled();
    println!("Part 1: {}", dist);
    println!();

    println!("=== Part 2 ===");
    program.rearrange();
    let dist = program.distance_travelled();
    println!("Part 2: {}", dist);

    Ok(())
}
