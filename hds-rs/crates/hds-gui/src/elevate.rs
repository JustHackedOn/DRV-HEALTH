//! "Restart as administrator" for Windows.
//!
//! Raw SMART needs an elevated process. Release builds ask for it in their
//! manifest; a debug build (or a copy started without the prompt) can restart
//! itself through the UAC prompt here. The new process starts first; this one
//! exits only when the prompt was accepted, so cancelling leaves the window as
//! it was. Linux elevates per scan through polkit instead, so there is no
//! button there.

/// Whether this platform offers the restart button.
pub fn available() -> bool {
    cfg!(windows)
}

/// Start this executable again through the UAC prompt, then exit.
#[cfg(windows)]
pub fn relaunch() {
    std::thread::spawn(|| {
        let Ok(exe) = std::env::current_exe() else {
            return;
        };
        // PowerShell single-quoted string: a quote is written twice.
        let path = exe.display().to_string().replace('\'', "''");
        let status = std::process::Command::new("powershell")
            .args([
                "-NoProfile",
                "-NonInteractive",
                "-WindowStyle",
                "Hidden",
                "-Command",
                &format!("Start-Process -FilePath '{path}' -Verb RunAs"),
            ])
            .status();
        if status.is_ok_and(|s| s.success()) {
            std::process::exit(0);
        }
    });
}

#[cfg(not(windows))]
pub fn relaunch() {}
