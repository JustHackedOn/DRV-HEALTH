//! Click feedback: short synthesized "haptic" sounds for presses.
//!
//! Desktop PCs have no haptic motor (Rune's `Tx::haptic` is a no-op on
//! Windows and Linux), so feedback is audible instead: a few tens of
//! milliseconds of a pitched-down sine with a tiny transient, the soft
//! "thock" phones play alongside a haptic tap. Nothing is read from disk;
//! every sound is generated here.
//!
//! The output opens lazily (or from [`warm`]) and stays open; each sound is
//! pushed into its buffer. Headless runs get Rune's silent output and tests
//! never open a device.

use std::f32::consts::TAU;
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::OnceLock;

use rune::{AudioOutput, AudioOutputSpec, SampleFormat};

/// What a press did; each gets its own sound.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Sound {
    /// Plain press: buttons, cards, nav items.
    Tap,
    /// A choice among options: tabs, segmented controls.
    Select,
    /// A look change: theme, material, font.
    Toggle,
    /// Starting work: scan, open, refresh.
    Confirm,
    /// Dismissing something.
    Close,
}

static ENABLED: AtomicBool = AtomicBool::new(true);
static OUTPUT: OnceLock<Option<AudioOutput>> = OnceLock::new();

const RATE: u32 = 48_000;
const VOLUME: f32 = 0.32;

pub fn set_enabled(on: bool) {
    ENABLED.store(on, Ordering::Relaxed);
}

/// Open the audio device ahead of the first click, off the UI thread.
pub fn warm() {
    if cfg!(test) {
        return;
    }
    std::thread::spawn(|| {
        let _ = output();
    });
}

fn output() -> Option<&'static AudioOutput> {
    OUTPUT
        .get_or_init(|| {
            let spec = AudioOutputSpec::new(SampleFormat::F32, RATE, 1)
                .app_name("Rust-DRV")
                .stream_name("Click feedback");
            let out = AudioOutput::open(spec).ok()?;
            out.play();
            Some(out)
        })
        .as_ref()
}

/// Play `sound` now (non-blocking). Silently does nothing when sounds are
/// off or no output device is available.
pub fn play(sound: Sound) {
    if cfg!(test) || !ENABLED.load(Ordering::Relaxed) {
        return;
    }
    let Some(out) = output() else {
        return;
    };
    let rate = out.sample_rate();
    let channels = usize::from(out.channels().max(1));
    let mono = synth(sound, rate);
    let frames: Vec<f32> = mono
        .iter()
        .flat_map(|&v| std::iter::repeat_n(v, channels))
        .collect();
    // I16 (or any later format) gets converted samples.
    let pushed = if out.format() == SampleFormat::F32 {
        out.push_f32(&frames)
    } else {
        let pcm: Vec<i16> = frames
            .iter()
            .map(|v| (v.clamp(-1.0, 1.0) * f32::from(i16::MAX)) as i16)
            .collect();
        out.push_i16(&pcm)
    };
    if pushed.is_ok() {
        // After an underrun the stream waits for `play` again.
        out.play();
    }
}

/// One voice: a sine gliding from `f0` to `f1` Hz over `ms`, with a fast
/// attack and an exponential decay of time constant `tau_ms`.
struct Voice {
    f0: f32,
    f1: f32,
    ms: f32,
    tau_ms: f32,
    gain: f32,
    /// Delay before the voice starts.
    at_ms: f32,
}

/// `Voice` in table order: glide `f0`→`f1` Hz, length, decay, gain, delay.
const fn voice(f0: f32, f1: f32, ms: f32, tau_ms: f32, gain: f32, at_ms: f32) -> Voice {
    Voice {
        f0,
        f1,
        ms,
        tau_ms,
        gain,
        at_ms,
    }
}

fn synth(sound: Sound, rate: u32) -> Vec<f32> {
    let (voices, click): (&[Voice], f32) = match sound {
        Sound::Tap => (&[voice(230.0, 120.0, 45.0, 11.0, 1.0, 0.0)], 0.35),
        Sound::Select => (&[voice(1250.0, 900.0, 32.0, 7.0, 0.55, 0.0)], 0.20),
        Sound::Toggle => (
            &[
                voice(660.0, 620.0, 40.0, 10.0, 0.55, 0.0),
                voice(990.0, 940.0, 55.0, 14.0, 0.50, 38.0),
            ],
            0.15,
        ),
        Sound::Confirm => (
            &[
                voice(520.0, 560.0, 60.0, 16.0, 0.55, 0.0),
                voice(780.0, 840.0, 90.0, 26.0, 0.55, 55.0),
            ],
            0.20,
        ),
        Sound::Close => (&[voice(420.0, 260.0, 50.0, 12.0, 0.7, 0.0)], 0.25),
    };
    let sr = rate as f32;
    let len_ms = voices
        .iter()
        .map(|v| v.at_ms + v.ms)
        .fold(0.0_f32, f32::max);
    let len = (len_ms / 1000.0 * sr) as usize + 1;
    let mut out = vec![0.0_f32; len];

    for v in voices {
        let start = (v.at_ms / 1000.0 * sr) as usize;
        let n = (v.ms / 1000.0 * sr) as usize;
        let mut phase = 0.0_f32;
        for i in 0..n {
            let t = i as f32 / sr;
            let p = i as f32 / n as f32;
            // Exponential glide reads as a pitch "drop" rather than a sweep.
            let f = v.f0 * (v.f1 / v.f0).powf(p);
            phase += TAU * f / sr;
            let attack = (t / 0.0015).min(1.0);
            let decay = (-t * 1000.0 / v.tau_ms).exp();
            // Fade the tail to exactly zero so a voice never ends in a click.
            let tail = ((1.0 - p) * 8.0).min(1.0);
            if let Some(s) = out.get_mut(start + i) {
                *s += phase.sin() * attack * decay * tail * v.gain;
            }
        }
    }

    // The transient: ~2 ms of decaying noise, the "tick" of a key switch.
    let mut seed: u32 = 0x9E37_79B9;
    let tick = (0.002 * sr) as usize;
    for (i, s) in out.iter_mut().take(tick).enumerate() {
        seed = seed.wrapping_mul(1_664_525).wrapping_add(1_013_904_223);
        let noise = (seed >> 9) as f32 / (1u32 << 23) as f32 * 2.0 - 1.0;
        let env = 1.0 - i as f32 / tick as f32;
        *s += noise * env * env * click;
    }

    for s in &mut out {
        *s = (*s * VOLUME).clamp(-1.0, 1.0);
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn sounds_are_short_bounded_and_end_silent() {
        for sound in [
            Sound::Tap,
            Sound::Select,
            Sound::Toggle,
            Sound::Confirm,
            Sound::Close,
        ] {
            let pcm = synth(sound, RATE);
            assert!(
                pcm.len() < RATE as usize / 5,
                "{sound:?} longer than 200 ms"
            );
            assert!(pcm.iter().all(|s| s.abs() <= 1.0));
            assert!(pcm.iter().any(|s| s.abs() > 0.01), "{sound:?} is silent");
            assert!(
                pcm.last().unwrap().abs() < 0.01,
                "{sound:?} ends in a click"
            );
        }
    }
}
