//! Windows: every build embeds the Rust-DRV icon (`assets/rust-drv.ico`), so
//! Explorer, the taskbar and Alt-Tab show the logo. Release builds also
//! embed a manifest asking for administrator rights, so one UAC prompt at
//! launch gives the window raw SMART access. Debug builds leave that out so
//! `cargo run` and the headless `--snap` tooling work from an ordinary shell
//! (they then show the "limited" banner instead).

fn main() {
    println!("cargo:rerun-if-changed=build.rs");
    println!("cargo:rerun-if-changed=../../assets/rust-drv.ico");
    #[cfg(windows)]
    {
        use embed_manifest::manifest::ExecutionLevel;
        use embed_manifest::{embed_manifest, new_manifest};

        if std::env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("windows") {
            return;
        }
        let dir = std::path::PathBuf::from(std::env::var("CARGO_MANIFEST_DIR").unwrap());
        let ico = dir.join("../../assets/rust-drv.ico");
        let out = std::path::PathBuf::from(std::env::var("OUT_DIR").unwrap());
        let rc = out.join("rust-drv.rc");
        // windres wants forward slashes inside the script.
        let ico = ico.to_string_lossy().replace('\\', "/");
        std::fs::write(&rc, format!("1 ICON \"{ico}\"\n"))
            .expect("writing the icon resource script");
        embed_resource::compile(&rc, embed_resource::NONE)
            .manifest_optional()
            .expect("embedding the Windows icon failed");

        if std::env::var("PROFILE").as_deref() == Ok("release") {
            let manifest = new_manifest("RustDRV")
                .requested_execution_level(ExecutionLevel::RequireAdministrator);
            embed_manifest(manifest).expect("embedding the Windows manifest failed");
        }
    }
}
