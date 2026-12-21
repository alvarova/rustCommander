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
/// devuelve también la ruta padre como primera entrada `..`.
pub fn read_directory(path: &Path, sort: SortMode) -> std::io::Result<Vec<Entry>> {
    let mut entries = Vec::new();
    if let Some(parent) = path.parent().filter(|parent| *parent != path) {
        entries.push(Entry {
            name: "..".to_owned(),
            path: parent.to_path_buf(),
            kind: EntryKind::Directory,
            size: 0,
            modified: None,
        });
    }
    for item in fs::read_dir(path)? {
        let item = item?;
        if let Ok(entry) = Entry::from_path(item.path()) {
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
    Ok(entries)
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
}
