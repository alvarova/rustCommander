//! Instancia única (equivalente al `FindWindowA` de `FUN_00404030`).
//!
//! En Linux no hay un registro de ventanas global fiable entre toolkits, así
//! que se usa un archivo de bloqueo con `create_new` y el PID del proceso.

use std::fs::{self, OpenOptions};
use std::io::Write;
use std::path::{Path, PathBuf};

#[derive(Clone, Debug)]
pub struct InstanceLock {
    path: PathBuf,
}

impl InstanceLock {
    pub fn new(directory: impl Into<PathBuf>) -> Self {
        Self {
            path: directory
                .into()
                .join(format!("rustcommander-{}.lock", whoami())),
        }
    }

    pub fn path(&self) -> &Path {
        &self.path
    }

    /// Adquiere el bloqueo. Devuelve `false` si otra instancia viva lo tiene.
    /// Un archivo de un proceso ya terminado se considera obsoleto y se limpia.
    pub fn try_acquire(&self) -> std::io::Result<bool> {
        match self.create() {
            Ok(()) => Ok(true),
            Err(e) if e.kind() == std::io::ErrorKind::AlreadyExists => {
                if self.owner_alive() {
                    Ok(false)
                } else {
                    fs::remove_file(&self.path)?;
                    self.create()?;
                    Ok(true)
                }
            }
            Err(e) => Err(e),
        }
    }

    fn create(&self) -> std::io::Result<()> {
        if let Some(parent) = self.path.parent() {
            fs::create_dir_all(parent)?;
        }
        let mut file = OpenOptions::new()
            .write(true)
            .create_new(true)
            .open(&self.path)?;
        writeln!(file, "{}", std::process::id())
    }

    fn owner_alive(&self) -> bool {
        fs::read_to_string(&self.path)
            .ok()
            .and_then(|text| text.trim().parse::<u32>().ok())
            .is_some_and(process_alive)
    }
}

fn whoami() -> u32 {
    // El usuario basta para separar instancias de sesiones distintas.
    std::env::var("UID")
        .ok()
        .and_then(|s| s.parse().ok())
        .unwrap_or(1000)
}

fn process_alive(pid: u32) -> bool {
    Path::new("/proc").join(pid.to_string()).exists()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn second_acquire_sees_the_live_owner() {
        let dir = std::env::temp_dir().join(format!("rc-lock-test-{}", std::process::id()));
        let lock = InstanceLock::new(dir);
        let _ = fs::remove_file(lock.path());
        assert!(lock.try_acquire().unwrap());
        assert!(!lock.try_acquire().unwrap());
        fs::remove_file(lock.path()).ok();
    }
}
