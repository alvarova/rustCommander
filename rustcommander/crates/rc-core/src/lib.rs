//! Dominio de RustCommander, derivado del análisis de Total Commander 11.51 x64.
//!
//! Esta capa no depende de GUI: modela los dos paneles de archivos, la selección,
//! el orden y las cadenas de recursos RT_STRING recuperadas del ejecutable original.

pub mod commands;
pub mod config;
pub mod external;
pub mod favorites;
pub mod fs;
pub mod instance;
pub mod jobs;
pub mod location;
pub mod ops;
pub mod rt_strings;
pub mod state;

pub use commands::Command;
pub use config::Config;
pub use favorites::Favorite;
pub use fs::{Entry, EntryKind, SortMode};
pub use instance::InstanceLock;
pub use jobs::{JobEvent, JobHandle, JobProgress, JobStatus};
pub use ops::{ActionKind, Operation, OperationKind, PlannedAction};
pub use state::{AppState, PanelSide, PanelState};

/// Versión del original que sirve de referencia (HISTORY.TXT / RT_VERSION).
pub const REFERENCE_VERSION: &str = "11.51";

/// Nombres tentativos de las anclas de código, validados por strings y Ghidra.
pub mod anchors {
    pub const INIT_APPLICATION: u64 = 0x404030;
    pub const SSL_BINDING: u64 = 0xa102a0;
    pub const FTP_CONTROL: u64 = 0xa95bf0;
    pub const THEME_PAINTER: u64 = 0x955670;
    pub const TXT_TO_HTML: u64 = 0xad3990;
    pub const COMMAND_PARSER: u64 = 0x83a190;
    pub const TIFF_DECODER: u64 = 0x87a980;
    pub const FS_PLUGIN_API: u64 = 0x78a380;
    pub const TOKENIZER: u64 = 0xa5ae30;
    pub const FILE_TYPES: u64 = 0x638bc0;
    pub const WINDOWS_VERSION: u64 = 0x527bc0;
    pub const WINSOCK_BINDING: u64 = 0xaa9b10;
}
