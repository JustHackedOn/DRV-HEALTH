use std::io;

/// Errors shared by probes, parsers, scoring and the CLI.
#[derive(Debug, thiserror::Error)]
pub enum HdsError {
    #[error("I/O error: {0}")]
    Io(#[from] io::Error),

    #[error("permission denied: {0}")]
    PermissionDenied(String),

    #[error("device not found: {0}")]
    DeviceNotFound(String),

    #[error("unsupported: {0}")]
    Unsupported(String),

    #[error("parse error: {0}")]
    Parse(String),

    #[error("timeout: {0}")]
    Timeout(String),

    #[error("not elevated: administrator/root privileges are required")]
    NotElevated,

    #[error("invalid argument: {0}")]
    InvalidArgument(String),

    #[error("{0}")]
    Other(String),
}

impl HdsError {
    /// Map an I/O error to the most specific variant we can infer.
    pub fn from_io(context: impl Into<String>, error: io::Error) -> Self {
        let context = context.into();
        match error.kind() {
            io::ErrorKind::PermissionDenied => Self::PermissionDenied(context),
            io::ErrorKind::NotFound => Self::DeviceNotFound(context),
            io::ErrorKind::TimedOut => Self::Timeout(context),
            _ => Self::Io(error),
        }
    }

    pub fn is_permission(&self) -> bool {
        matches!(self, Self::PermissionDenied(_) | Self::NotElevated)
    }

    pub fn is_unsupported(&self) -> bool {
        matches!(self, Self::Unsupported(_))
    }
}

pub type Result<T> = std::result::Result<T, HdsError>;
