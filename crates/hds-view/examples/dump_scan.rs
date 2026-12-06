//! Print the exact view model the desktop window receives for a capture.
//!
//! Used to inspect or diff what the UI will render, without starting a window:
//!   `cargo run -p hds-view --example dump_scan -- /tmp/live.json`

use std::path::PathBuf;

fn main() {
    let Some(path) = std::env::args().nth(1) else {
        eprintln!("usage: dump_scan <capture.json>");
        std::process::exit(64);
    };

    match hds_view::scan_capture(&PathBuf::from(path), hds_view::parse_profile("hds")) {
        Ok(scan) => match serde_json::to_string_pretty(&scan) {
            Ok(json) => println!("{json}"),
            Err(error) => {
                eprintln!("error: serialising the view model failed: {error}");
                std::process::exit(1);
            }
        },
        Err(error) => {
            eprintln!("error: {error}");
            std::process::exit(1);
        }
    }
}
