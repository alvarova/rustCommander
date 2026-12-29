//! Modelo mínimo de un panel de archivos.

use std::fs;
use std::path::{Path, PathBuf};
use std::time::SystemTime;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum EntryKind {
    Directory,
    File,
    Symlink,
}

#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Entry {
    pub name: String,
    pub path: PathBuf,
    pub kind: EntryKind,
    pub size: u64,
    pub modified: Option<SystemTime>,
}

impl Entry {
    pub fn from_path(path: PathBuf) -> std::io::Result<Self> {
        let meta = fs::symlink_metadata(&path)?;
        let file_type = meta.file_type();
        let kind = if file_type.is_symlink() {
            EntryKind::Symlink
        } else if file_type.is_dir() {
            EntryKind::Directory
        } else {
            EntryKind::File
        };
        let name = path
            .file_name()
            .map(|n| n.to_string_lossy().into_owned())
            .unwrap_or_else(|| path.to_string_lossy().into_owned());
        Ok(Self {
            name,
            path,
            kind,
            size: meta.len(),
            modified: meta.modified().ok(),
        })
    }

    pub fn display_size(&self) -> String {
        match self.kind {
            EntryKind::Directory => "<DIR>".to_owned(),
            _ if self.size < 1024 => format!("{}", self.size),
            _ if self.size < 1024 * 1024 => format!("{:.1} K", self.size as f64 / 1024.0),
            _ => format!("{:.1} M", self.size as f64 / (1024.0 * 1024.0)),
        }
    }

    /// Extensión del nombre, sin punto, o cadena vacía.
    pub fn extension(&self) -> String {
        Path::new(&self.name)
            .extension()
            .and_then(|ext| ext.to_str())
            .unwrap_or("")
            .to_owned()
    }

    /// Fecha de modificación en UTC (`AAAA-MM-DD HH:MM`), o `—` si no está disponible.
    pub fn display_modified(&self) -> String {
        format_modified(self.modified)
    }
}

/// Convierte `SystemTime` a `AAAA-MM-DD HH:MM` en UTC sin dependencias externas.
pub fn format_modified(time: Option<SystemTime>) -> String {
    let Some(time) = time else {
        return "—".to_owned();
    };
    let Ok(duration) = time.duration_since(SystemTime::UNIX_EPOCH) else {
        return "—".to_owned();
    };
    let secs = duration.as_secs();
    let days = (secs / 86_400) as i64;
    let time_of_day = secs % 86_400;
    let hour = time_of_day / 3_600;
    let minute = (time_of_day % 3_600) / 60;

    // Algoritmo civil-from-days (Howard Hinnant), válido para fechas prolepticas.
    let z = days + 719_468;
    let era = if z >= 0 { z } else { z - 146_096 } / 146_097;
    let doe = (z - era * 146_097) as u64;
    let yoe = (doe - doe / 1460 + doe / 36_524 - doe / 146_096) / 365;
    let y = yoe as i64 + era * 400;
    let doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    let mp = (5 * doy + 2) / 153;
    let d = doy - (153 * mp + 2) / 5 + 1;
    let m = if mp < 10 { mp + 3 } else { mp - 9 };
    let year = if m <= 2 { y + 1 } else { y };
    format!("{year:04}-{m:02}-{d:02} {hour:02}:{minute:02}")
}

#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum SortMode {
    #[default]
    Name,
    Extension,
    Size,
    Modified,
}

/// Lee un directorio, ordena las carpetas primero (como Total Commander) y
/// devuelve también la ruta padre como primera entrada `..`, siempre
/// primero sin importar el modo de orden (RC-024).
pub fn read_directory(path: &Path, sort: SortMode) -> std::io::Result<Vec<Entry>> {
    read_directory_with_hidden(path, sort, true)
}

/// Lee las entradas visibles según la política del panel. El padre sintético
/// nunca se considera oculto.
pub fn read_directory_with_hidden(
    path: &Path,
    sort: SortMode,
    show_hidden: bool,
) -> std::io::Result<Vec<Entry>> {
    let parent = path
        .parent()
        .filter(|parent| *parent != path)
        .map(|parent| Entry {
            name: "..".to_owned(),
            path: parent.to_path_buf(),
            kind: EntryKind::Directory,
            size: 0,
            modified: None,
        });
    let mut entries = Vec::new();
    for item in fs::read_dir(path)? {
        let item = item?;
        if let Ok(entry) = Entry::from_path(item.path())
            && (show_hidden || !is_hidden(&entry))
        {
            entries.push(entry);
        }
    }
    entries.sort_by(|a, b| {
        let dirs = (b.kind == EntryKind::Directory).cmp(&(a.kind == EntryKind::Directory));
        if dirs != std::cmp::Ordering::Equal {
            return dirs;
        }
        match sort {
            SortMode::Name => a.name.cmp(&b.name),
            SortMode::Extension => {
                let ea = Path::new(&a.name)
                    .extension()
                    .and_then(|x| x.to_str())
                    .unwrap_or("");
                let eb = Path::new(&b.name)
                    .extension()
                    .and_then(|x| x.to_str())
                    .unwrap_or("");
                ea.cmp(eb).then_with(|| a.name.cmp(&b.name))
            }
            SortMode::Size => b.size.cmp(&a.size).then_with(|| a.name.cmp(&b.name)),
            SortMode::Modified => b
                .modified
                .cmp(&a.modified)
                .then_with(|| a.name.cmp(&b.name)),
        }
    });
    // RC-024: `..` no participa del ordenamiento; va siempre primero
    // (por tamaño o fecha caía al final de los directorios tras refrescar).
    if let Some(parent) = parent {
        entries.insert(0, parent);
    }
    Ok(entries)
}

#[cfg(not(windows))]
fn is_hidden(entry: &Entry) -> bool {
    entry.name.starts_with('.')
}

#[cfg(windows)]
fn is_hidden(entry: &Entry) -> bool {
    use std::os::windows::fs::MetadataExt;
    const FILE_ATTRIBUTE_HIDDEN: u32 = 0x2;
    entry.name.starts_with('.')
        || fs::symlink_metadata(&entry.path)
            .map(|m| m.file_attributes() & FILE_ATTRIBUTE_HIDDEN != 0)
            .unwrap_or(true)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn entry_kind_and_display_size() {
        let here = PathBuf::from(env!("CARGO_MANIFEST_DIR"));
        let e = Entry::from_path(here).unwrap();
        assert_eq!(e.kind, EntryKind::Directory);
        assert_eq!(e.display_size(), "<DIR>");
    }

    #[test]
    fn formats_extension_and_modified_utc() {
        assert_eq!(
            format_modified(Some(SystemTime::UNIX_EPOCH)),
            "1970-01-01 00:00"
        );
        assert_eq!(
            format_modified(Some(
                SystemTime::UNIX_EPOCH + std::time::Duration::from_secs(86_400 * 20_000 + 3_661)
            )),
            "2024-10-04 01:01"
        );
        assert_eq!(format_modified(None), "—");
        let entry = Entry {
            name: "nota.txt".into(),
            path: PathBuf::from("nota.txt"),
            kind: EntryKind::File,
            size: 12,
            modified: None,
        };
        assert_eq!(entry.extension(), "txt");
    }

    #[test]
    fn parent_entry_stays_first_in_every_sort_mode() {
        // RC-024: `..` no debe hundirse al final de los directorios al
        // ordenar por tamaño (size 0) o fecha (sin modificación).
        let base = std::env::temp_dir().join(format!(
            "rc-fs-parent-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        std::fs::create_dir_all(base.join("zeta")).unwrap();
        std::fs::create_dir_all(base.join("alfa")).unwrap();
        std::fs::write(base.join("big.bin"), vec![0u8; 100]).unwrap();
        std::fs::write(base.join("small.txt"), b"x").unwrap();
        for sort in [
            SortMode::Name,
            SortMode::Extension,
            SortMode::Size,
            SortMode::Modified,
        ] {
            let entries = read_directory(&base, sort).unwrap();
            assert_eq!(
                entries.first().map(|e| e.name.as_str()),
                Some(".."),
                "{sort:?}"
            );
            assert_eq!(entries[0].kind, EntryKind::Directory);
        }
        // El orden real entre entradas se conserva (archivos por tamaño).
        let by_size = read_directory(&base, SortMode::Size).unwrap();
        let names: Vec<&str> = by_size.iter().map(|e| e.name.as_str()).collect();
        let big = names.iter().position(|n| *n == "big.bin").unwrap();
        let small = names.iter().position(|n| *n == "small.txt").unwrap();
        assert!(big < small, "por tamaño: {names:?}");
        std::fs::remove_dir_all(base).unwrap();
    }
}
