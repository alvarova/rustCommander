//! Apertura externa de archivos mediante el asociador del sistema.
//!
//! Se construye un `std::process::Command` con la ruta como argumento directo:
//! nunca se interpola en una cadena de shell ni se interpreta como comando.

use std::ffi::OsString;
use std::fs;
use std::path::{Component, Path};
use std::process::Command;

/// Prepara el comando del sistema para abrir `path` fuera del proceso.
/// Rechaza `..`, directorios y rutas inexistentes; no ejecuta nada.
pub fn open_command(path: &Path) -> Result<Command, String> {
    if path.components().any(|c| c == Component::ParentDir)
        || path.file_name().is_some_and(|n| n == ".." || n == ".")
        || path.file_name().is_none()
    {
        return Err(format!("Ruta no abrible: {}", path.display()));
    }
    let meta = fs::symlink_metadata(path).map_err(|e| format!("{}: {e}", path.display()))?;
    if meta.is_dir() {
        return Err(format!(
            "Es un directorio, no un archivo: {}",
            path.display()
        ));
    }
    let arg = path.as_os_str().to_os_string();
    let (program, args): (&str, Vec<OsString>) = if cfg!(target_os = "windows") {
        (
            "cmd",
            vec![
                OsString::from("/C"),
                OsString::from("start"),
                OsString::new(),
                arg,
            ],
        )
    } else if cfg!(target_os = "macos") {
        ("open", vec![arg])
    } else {
        ("xdg-open", vec![arg])
    };
    let mut command = Command::new(program);
    command.args(args);
    Ok(command)
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::path::PathBuf;

    fn scratch(tag: &str) -> PathBuf {
        let dir = std::env::temp_dir().join(format!(
            "rc-external-{tag}-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        fs::create_dir_all(&dir).unwrap();
        dir
    }

    #[test]
    fn builds_opener_with_path_as_single_argument() {
        let dir = scratch("open");
        let file = dir.join("con espacio.txt");
        fs::write(&file, "x").unwrap();
        let command = open_command(&file).unwrap();
        let expected = if cfg!(target_os = "windows") {
            "cmd"
        } else if cfg!(target_os = "macos") {
            "open"
        } else {
            "xdg-open"
        };
        assert_eq!(command.get_program(), expected);
        assert_eq!(command.get_args().last(), Some(file.as_os_str()));
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn rejects_directories_missing_paths_and_parent_traversal() {
        let dir = scratch("reject");
        let file = dir.join("a.txt");
        fs::write(&file, "a").unwrap();
        assert!(open_command(&dir).is_err());
        assert!(open_command(&file.with_extension("inexistente")).is_err());
        assert!(open_command(Path::new("..")).is_err());
        assert!(open_command(&dir.join("..").join("a.txt")).is_err());
        assert!(open_command(Path::new(".")).is_err());
        fs::remove_dir_all(dir).ok();
    }
}
