//! Operaciones de archivo (F5 copiar, F6 mover, F8 borrar en Total Commander).
//!
//! Se separa `plan` de `execute`: la UI muestra primero el plan y solo lo aplica
//! cuando el usuario confirma, igual que los diálogos de confirmación del original.

use std::fs;
use std::path::{Path, PathBuf};

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum OperationKind {
    Copy,
    Move,
    Delete,
}

impl OperationKind {
    pub fn label(self) -> &'static str {
        match self {
            Self::Copy => "Copiar",
            Self::Move => "Mover",
            Self::Delete => "Borrar",
        }
    }
}

#[derive(Clone, Debug)]
pub struct Operation {
    pub kind: OperationKind,
    /// Entradas seleccionadas (archivos o directorios).
    pub sources: Vec<PathBuf>,
    /// Directorio de destino; se ignora para `Delete`.
    pub destination: PathBuf,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ActionKind {
    CreateDir,
    CopyFile,
    MoveFile,
    DeleteFile,
    DeleteDir,
}

#[derive(Clone, Debug)]
pub struct PlannedAction {
    pub kind: ActionKind,
    pub from: PathBuf,
    pub to: PathBuf,
    pub overwrite: bool,
}

/// Construye el plan. Devuelve error si no hay fuentes o si alguna no existe.
/// Los directorios se recorren de forma recursiva y se crean antes que sus hijos.
pub fn plan(op: &Operation) -> Result<Vec<PlannedAction>, String> {
    if op.sources.is_empty() {
        return Err("No hay elementos seleccionados".into());
    }
    if op.kind != OperationKind::Delete && op.destination.as_os_str().is_empty() {
        return Err("No hay directorio de destino".into());
    }

    let mut actions = Vec::new();
    for source in &op.sources {
        let meta = fs::symlink_metadata(source)
            .map_err(|e| format!("{}: {e}", source.display()))?;
        let name = source
            .file_name()
            .ok_or_else(|| format!("Ruta sin nombre: {}", source.display()))?;
        match op.kind {
            OperationKind::Delete => {
                if meta.is_dir() {
                    actions.push(PlannedAction {
                        kind: ActionKind::DeleteDir,
                        from: source.clone(),
                        to: PathBuf::new(),
                        overwrite: false,
                    });
                } else {
                    actions.push(PlannedAction {
                        kind: ActionKind::DeleteFile,
                        from: source.clone(),
                        to: PathBuf::new(),
                        overwrite: false,
                    });
                }
            }
            OperationKind::Copy => {
                let target = op.destination.join(name);
                if meta.is_dir() {
                    plan_copy_dir(source, &target, &mut actions)?;
                } else {
                    actions.push(PlannedAction {
                        kind: ActionKind::CopyFile,
                        from: source.clone(),
                        to: target.clone(),
                        overwrite: target.exists(),
                    });
                }
            }
            OperationKind::Move => {
                let target = op.destination.join(name);
                actions.push(PlannedAction {
                    kind: ActionKind::MoveFile,
                    from: source.clone(),
                    to: target.clone(),
                    overwrite: target.exists(),
                });
            }
        }
    }
    Ok(actions)
}

fn plan_copy_dir(source: &Path, target: &Path, actions: &mut Vec<PlannedAction>) -> Result<(), String> {
    actions.push(PlannedAction {
        kind: ActionKind::CreateDir,
        from: source.to_path_buf(),
        to: target.to_path_buf(),
        overwrite: target.exists(),
    });
    for item in fs::read_dir(source).map_err(|e| format!("{}: {e}", source.display()))? {
        let item = item.map_err(|e| e.to_string())?;
        let child = item.path();
        let name = child.file_name().ok_or_else(|| "entrada sin nombre".to_owned())?;
        let child_target = target.join(name);
        if item.file_type().map_err(|e| e.to_string())?.is_dir() {
            plan_copy_dir(&child, &child_target, actions)?;
        } else {
            actions.push(PlannedAction {
                kind: ActionKind::CopyFile,
                from: child,
                to: child_target.clone(),
                overwrite: child_target.exists(),
            });
        }
    }
    Ok(())
}

/// Ejecuta el plan en orden. Devuelve un resultado por acción.
pub fn execute(actions: &[PlannedAction]) -> Vec<Result<(), String>> {
    actions
        .iter()
        .map(|action| match action.kind {
            ActionKind::CreateDir => fs::create_dir_all(&action.to)
                .map_err(|e| format!("{}: {e}", action.to.display())),
            ActionKind::CopyFile => {
                if action.overwrite && action.to.exists() {
                    fs::remove_file(&action.to)
                        .map_err(|e| format!("{}: {e}", action.to.display()))?;
                }
                fs::copy(&action.from, &action.to)
                    .map(|_| ())
                    .map_err(|e| format!("{}: {e}", action.from.display()))
            }
            ActionKind::MoveFile => {
                if action.overwrite && action.to.exists() {
                    if action.to.is_dir() {
                        fs::remove_dir_all(&action.to)
                            .map_err(|e| format!("{}: {e}", action.to.display()))?;
                    } else {
                        fs::remove_file(&action.to)
                            .map_err(|e| format!("{}: {e}", action.to.display()))?;
                    }
                }
                fs::rename(&action.from, &action.to)
                    .map_err(|e| format!("{}: {e}", action.from.display()))
            }
            ActionKind::DeleteFile => fs::remove_file(&action.from)
                .map_err(|e| format!("{}: {e}", action.from.display())),
            ActionKind::DeleteDir => fs::remove_dir_all(&action.from)
                .map_err(|e| format!("{}: {e}", action.from.display())),
        })
        .collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    fn scratch(tag: &str) -> PathBuf {
        let dir = std::env::temp_dir().join(format!("rc-ops-{tag}-{}", std::process::id()));
        let _ = fs::remove_dir_all(&dir);
        fs::create_dir_all(&dir).unwrap();
        dir
    }

    #[test]
    fn copies_a_file_and_overwrites() {
        let dir = scratch("copy");
        let src = dir.join("src.txt");
        let dst = dir.join("dst");
        fs::create_dir(&dst).unwrap();
        fs::write(&src, "hola").unwrap();
        let op = Operation {
            kind: OperationKind::Copy,
            sources: vec![src.clone()],
            destination: dst.clone(),
        };
        let plan = plan(&op).unwrap();
        assert_eq!(plan.len(), 1);
        assert!(!plan[0].overwrite);
        assert!(execute(&plan).iter().all(Result::is_ok));
        assert_eq!(fs::read_to_string(dst.join("src.txt")).unwrap(), "hola");

        fs::write(dst.join("src.txt"), "viejo").unwrap();
        let plan = plan(&op).unwrap();
        assert!(plan[0].overwrite);
        assert!(execute(&plan).iter().all(Result::is_ok));
        assert_eq!(fs::read_to_string(dst.join("src.txt")).unwrap(), "hola");
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn copies_directory_recursively() {
        let dir = scratch("tree");
        let src = dir.join("arbol");
        let dst = dir.join("destino");
        fs::create_dir_all(src.join("sub")).unwrap();
        fs::create_dir(&dst).unwrap();
        fs::write(src.join("a.txt"), "a").unwrap();
        fs::write(src.join("sub").join("b.txt"), "b").unwrap();
        let plan = plan(&Operation {
            kind: OperationKind::Copy,
            sources: vec![src],
            destination: dst.clone(),
        })
        .unwrap();
        assert_eq!(plan.len(), 4);
        assert_eq!(plan[0].kind, ActionKind::CreateDir);
        assert!(execute(&plan).iter().all(Result::is_ok));
        assert_eq!(fs::read_to_string(dst.join("arbol/sub/b.txt")).unwrap(), "b");
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn moves_and_deletes() {
        let dir = scratch("move");
        let src = dir.join("mover.txt");
        let dst = dir.join("d");
        fs::create_dir(&dst).unwrap();
        fs::write(&src, "x").unwrap();
        let plan = plan(&Operation {
            kind: OperationKind::Move,
            sources: vec![src.clone()],
            destination: dst.clone(),
        })
        .unwrap();
        assert!(execute(&plan).iter().all(Result::is_ok));
        assert!(!src.exists());
        assert!(dst.join("mover.txt").exists());

        let plan = plan(&Operation {
            kind: OperationKind::Delete,
            sources: vec![dst.join("mover.txt")],
            destination: dir.clone(),
        })
        .unwrap();
        assert_eq!(plan[0].kind, ActionKind::DeleteFile);
        assert!(execute(&plan).iter().all(Result::is_ok));
        assert!(!dst.join("mover.txt").exists());
        fs::remove_dir_all(dir).ok();
    }
}
