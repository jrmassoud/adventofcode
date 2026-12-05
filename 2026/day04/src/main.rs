mod day4;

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
            bail!("no input provided");
        }
    };

    let input_reader = BufReader::new(
        File::open(&input_name)
            .with_context(|| format!("failed to open `{}`", input_name.display()))?,
    );
    let codes = day4::read_input(input_reader)
        .with_context(|| format!("failed to read `{}`", input_name.display()))?;

    println!("=== Part 1 ===");
    let sum: usize = codes
        .iter()
        .map(|code| code.get_min_instruction().len())
        .sum();
    println!("Sum: {}", sum);
    println!();

    println!("=== Part 2 ===");
    let long_code = day4::combine_barcodes(&codes);
    let instruction = long_code.get_min_instruction();
    println!("Length: {}", instruction.len());

    Ok(())
}
