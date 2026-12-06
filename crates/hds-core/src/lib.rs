//! Core data model shared by every Rust-DRV crate.
//!
//! Nothing in this crate touches hardware. All values are normalized: bytes,
//! degrees Celsius, hours, days, seconds. JSON output is stable and versioned.

#![forbid(unsafe_code)]

pub mod error;
pub mod id;
pub mod model;

pub use error::{HdsError, Result};
pub use model::*;
