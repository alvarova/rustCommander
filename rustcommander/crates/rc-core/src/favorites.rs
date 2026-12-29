//! Favoritos compartidos por los paneles, independientes del INI y de la GUI.
use std::io::{self, Write};
use std::path::{Path, PathBuf};

#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Favorite {
    pub name: String,
    pub path: PathBuf,
    pub note: String,
}

const HEADER: &str = "rustcommander-favorites-v1";

pub fn default_path() -> Option<PathBuf> {
    if let Some(path) = std::env::var_os("RUSTCOMMANDER_FAVORITES").filter(|p| !p.is_empty()) {
        return Some(PathBuf::from(path));
    }
    #[cfg(target_os = "windows")]
    let base = std::env::var_os("APPDATA").map(PathBuf::from);
    #[cfg(target_os = "macos")]
    let base = std::env::var_os("HOME")
        .map(|home| PathBuf::from(home).join("Library/Application Support"));
    #[cfg(not(any(target_os = "windows", target_os = "macos")))]
    let base = std::env::var_os("XDG_CONFIG_HOME")
        .map(PathBuf::from)
        .filter(|p| p.is_absolute())
        .or_else(|| std::env::var_os("HOME").map(|home| PathBuf::from(home).join(".config")));
    base.map(|p| p.join("rustcommander").join("favorites.tsv"))
}

fn invalid(message: &str) -> io::Error {
    io::Error::new(io::ErrorKind::InvalidData, message)
}

fn encode(value: &str) -> String {
    let mut result = String::new();
    for ch in value.chars() {
        match ch {
            '\\' => result.push_str("\\\\"),
            '\t' => result.push_str("\\t"),
            '\n' => result.push_str("\\n"),
            '\r' => result.push_str("\\r"),
            _ => result.push(ch),
        }
    }
    result
}

fn decode(value: &str) -> io::Result<String> {
    let mut chars = value.chars();
    let mut result = String::new();
    while let Some(ch) = chars.next() {
        result.push(if ch == '\\' {
            match chars.next() {
                Some('\\') => '\\',
                Some('t') => '\t',
                Some('n') => '\n',
                Some('r') => '\r',
                _ => return Err(invalid("Escape inválido en favoritos")),
            }
        } else {
            ch
        });
    }
    Ok(result)
}

fn validate(favorites: &[Favorite]) -> io::Result<()> {
    let mut paths = std::collections::BTreeSet::new();
    for favorite in favorites {
        if favorite.name.trim().is_empty() {
            return Err(invalid("El nombre del favorito no puede estar vacío"));
        }
        if !favorite.path.is_absolute() || favorite.path.to_str().is_none() {
            return Err(invalid("La ubicación debe ser una ruta absoluta Unicode"));
        }
        if !paths.insert(&favorite.path) {
            return Err(invalid("La ubicación ya está guardada en favoritos"));
        }
    }
    Ok(())
}

pub fn load(path: &Path) -> io::Result<Vec<Favorite>> {
    let contents = match std::fs::read_to_string(path) {
        Ok(contents) => contents,
        Err(error) if error.kind() == io::ErrorKind::NotFound => return Ok(Vec::new()),
        Err(error) => return Err(error),
    };
    let mut lines = contents.lines();
    if lines.next() != Some(HEADER) {
        return Err(invalid("Formato de favoritos desconocido"));
    }
    let mut favorites = Vec::new();
    for line in lines {
        let mut fields = line.split('\t');
        let (Some(name), Some(location), Some(note), None) =
            (fields.next(), fields.next(), fields.next(), fields.next())
        else {
            return Err(invalid("Registro de favorito inválido"));
        };
        favorites.push(Favorite {
            name: decode(name)?,
            path: PathBuf::from(decode(location)?),
            note: decode(note)?,
        });
    }
    validate(&favorites)?;
    Ok(favorites)
}

/// Validar y reemplazar el archivo solo después de escribir el temporal completo.
pub fn save(path: &Path, favorites: &[Favorite]) -> io::Result<()> {
    validate(favorites)?;
    let mut contents = format!("{HEADER}\n");
    for favorite in favorites {
        contents.push_str(&format!(
            "{}\t{}\t{}\n",
            encode(&favorite.name),
            encode(favorite.path.to_str().expect("ruta validada")),
            encode(&favorite.note),
        ));
    }
    if let Some(parent) = path.parent().filter(|p| !p.as_os_str().is_empty()) {
        std::fs::create_dir_all(parent)?;
    }
    let suffix = std::time::SystemTime::now()
        .duration_since(std::time::UNIX_EPOCH)
        .unwrap_or_default()
        .as_nanos();
    let mut temp_name = path.as_os_str().to_os_string();
    temp_name.push(format!(".tmp-{}-{suffix}", std::process::id()));
    let temp = PathBuf::from(temp_name);
    let mut options = std::fs::OpenOptions::new();
    options.write(true).create_new(true);
    #[cfg(unix)]
    {
        use std::os::unix::fs::OpenOptionsExt;
        options.mode(0o600);
    }
    let mut file = options.open(&temp)?;
    let result = file
        .write_all(contents.as_bytes())
        .and_then(|()| file.sync_all());
    drop(file);
    let result = result.and_then(|()| std::fs::rename(&temp, path));
    if result.is_err() {
        let _ = std::fs::remove_file(&temp);
    }
    result
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn favorites_roundtrip_and_invalid_save_preserves_previous_file() {
        let dir = std::env::temp_dir().join(format!(
            "rc-favorites-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        let path = dir.join("favorites.tsv");
        assert!(load(&path).unwrap().is_empty());
        let favorites = vec![Favorite {
            name: "Proyectos ñ".into(),
            path: dir.join("Carpeta con espacios"),
            note: "línea 1\nlínea 2\tcon \\ barra\r".into(),
        }];
        save(&path, &favorites).unwrap();
        assert_eq!(load(&path).unwrap(), favorites);
        assert!(save(&path, &[favorites[0].clone(), favorites[0].clone()]).is_err());
        assert_eq!(load(&path).unwrap(), favorites);
        let mut changed = favorites.clone();
        changed[0].note = "nueva nota".into();
        save(&path, &changed).unwrap();
        assert_eq!(load(&path).unwrap(), changed);
        std::fs::write(&path, "corrupto").unwrap();
        assert!(load(&path).is_err());
        std::fs::remove_dir_all(dir).unwrap();
    }
}
