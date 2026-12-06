# Rust-DRV (`hds-gui`) on Windows — manual UAC checklist

The Windows side of the elevation work cannot be exercised on this Linux host, so
this is the short list to run once on a real Windows machine. Everything here is
about the manifest and the rights the app gets; the scoring itself is the same
engine and is already covered by the Linux tests and the fixture parity test.

## What the code does

`crates/hds-gui/build.rs` embeds a manifest with

```xml
<requestedExecutionLevel level="requireAdministrator" uiAccess="false"/>
```

in **release** builds only (via the `embed-manifest` crate), so Windows shows one
UAC prompt when the app starts. Debug builds carry no such manifest. Once started, the window is
already elevated and `scan` reads raw devices in-process — the Linux
`pkexec` collector (`--elevated-scan`) is not used on Windows at all.

## Verified on this host (Linux)

On this Linux host, the Windows target (`x86_64-pc-windows-msvc`) and its
`rust-std` component are installed, which is enough to **type-check** the
Windows-specific code:

```
rustup target add x86_64-pc-windows-msvc   # add std (done here)
cargo check --release --target x86_64-pc-windows-msvc -p hds-gui
```

That confirms the Windows-gated code (`hds-probe-windows`, the manifest string
in `build.rs`) types, but **cargo check does not link**, so it does not produce
a runnable binary. A real Windows release binary requires a Windows host with a
working MSVC toolchain (or a `x86_64-pc-windows-gnu` GDB cross-toolchain, see
below).

## Build checklist (the actual Windows host)

1. **Toolchain**
   - MSVC: Visual Studio "Desktop development with C++" (or equivalent with the
     linker/SDK), targeting `x86_64-pc-windows-msvc`, **or** GNU: `mingw-w64`
     targeting `x86_64-pc-windows-gnu` (no mingw toolchain is available on this
     host, so this host cannot build the GNU cross binary either).
   - Webview2 runtime installed on the target machine (Tauri 2 uses WebView2).

2. **Build**
   On the Windows machine:
   ```
   rustup target add x86_64-pc-windows-msvc
   cargo build --release -p hds-gui
   ```
   Expect `target\release\rust-drv.exe`, no build-script error.

3. **Manifest is embedded**
   ```
   mt.exe -inputresource:target\release\rust-drv.exe;#1 -out:extracted.manifest
   ```
   or Sysinternals `sigcheck -m rust-drv.exe`. Expect `level="requireAdministrator"`.

4. **UAC prompt at launch**
   Run `rust-drv.exe` (e.g. from Explorer or an admin-free shell). Expect one UAC
   dialog, shield icon, publisher shown as unsigned/unknown for a local build.
   No window appears before this prompt.

5. **Declining UAC does not start the app**
   Click **No**: no window, no leftover process, no error dialog.

6. **Accepting UAC starts an elevated window**
   Run again, click **Yes**. Task Manager → Details → add the **Elevated**
   column → `rust-drv.exe` shows **Yes**.

7. **Exact data, no banner**
   In the window: real percentages, ring says a number (not `n/a`), temperature
   and power-on hours filled, SMART rows present, and the yellow "No raw device
   access" banner absent.

8. **Numbers match the CLI**
   In an **elevated** PowerShell (same commit): `.\hds.exe report` and
   `.\hds.exe show <model>`. Compare health, performance, temperature, power-on
   hours and the raw value of attribute 194 with the GUI. Expect identical values.

9. **Unelevated comparison (why the manifest exists)**
   Run the CLI unelevated (or strip the manifest from a scratch copy with
   `mt.exe -remove`) and confirm the `n/a` scores plus the explained refusal that
   the admin rights buy.

10. **Capture path still works**
    Drop a `live.json` produced by `hds probe --out live.json` on the window.
    Expect the same numbers, source showing the file, no UAC, no prompt.

11. **UAC disabled (edge case)**
    On a machine with `EnableLUA=0`, `requireAdministrator` is not enforced:
    expect the app to start without a prompt and still show exact data. Nothing
    should crash.

12. **Alternates not wired up**
    On a machine that cannot use MSVC (e.g. only GNU cross-compilation), the
    app must still build and show the manifest. There is no "fallback to
    GNU" path here — that is a separate decision: add
    `x86_64-pc-windows-gnu` build + WebView2 loader setup, or skip it.

## Known gaps (this host)

- No MSVC linker on this host, so the release binary is not produced here: the
  Windows release build must run on a Windows machine (step 2).
- No `x86_64-pc-windows-gnu` GDB linker either, so GNU cross-build is not
  possible from here either; only the MSVC target's type-checking works away from
  Windows.
- WebView2 loader bundling is skipped here: on Windows the runtime must be
  present (or bundled) — consult the Tauri 2 Windows docs on that question.

## Report back

If any step differs, note the step number, the host, toolchain used, and whether
the app was signed. Steps 4 and 6 fail first when the manifest is not embedded,
so check them before anything else.
