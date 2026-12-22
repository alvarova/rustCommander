//! Operaciones de archivo (F5 copiar, F6 mover, F8 borrar en Total Commander).
//!
//! Se separa `plan` de `execute`: la UI muestra primero el plan y solo lo aplica
//! cuando el usuario confirma, igual que los diálogos de confirmación del original.
//! `plan` valida rutas y marca conflictos de sobrescritura; `execute` exige
//! confirmación explícita (`allow_overwrite`) antes de reemplazar un destino.

use std::fs;
use std::path::{Component, Path, PathBuf};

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

impl ActionKind {
    pub fn label(self) -> &'static str {
        match self {
            Self::CreateDir => "Crear carpeta",
            Self::CopyFile => "Copiar archivo",
            Self::MoveFile => "Mover archivo",
            Self::DeleteFile => "Borrar archivo",
            Self::DeleteDir => "Borrar carpeta",
        }
    }
}

#[derive(Clone, Debug)]
pub struct PlannedAction {
    pub kind: ActionKind,
    pub from: PathBuf,
    pub to: PathBuf,
    /// `true` cuando la acción reemplazaría un destino existente.
    pub overwrite: bool,
}

/// Comprueba que una ruta no contenga navegación explícita al padre (`..`).
fn rejects_parent_traversal(path: &Path) -> Result<(), String> {
    if path.components().any(|c| c == Component::ParentDir)
        || path.file_name().is_some_and(|n| n == ".." || n == ".")
    {
        return Err(format!(
            "Ruta de navegación al padre no permitida: {}",
            path.display()
        ));
    }
    Ok(())
}

/// Resuelve una ruta existente para detectar alias (symlinks, `..`, rutas relativas).
fn canonical(path: &Path) -> Result<PathBuf, String> {
    fs::canonicalize(path).map_err(|e| format!("{}: {e}", path.display()))
}

/// Valida la operación antes de recorrer el árbol y devuelve el destino canónico.
fn validate_operation(op: &Operation) -> Result<Option<PathBuf>, String> {
    if op.sources.is_empty() {
        return Err("No hay elementos seleccionados".into());
    }
    let destination = if op.kind == OperationKind::Delete {
        None
    } else {
        if op.destination.as_os_str().is_empty() {
            return Err("No hay directorio de destino".into());
        }
        rejects_parent_traversal(&op.destination)?;
        let meta = fs::metadata(&op.destination)
            .map_err(|e| format!("{}: {e}", op.destination.display()))?;
        if !meta.is_dir() {
            return Err(format!(
                "El destino no es un directorio: {}",
                op.destination.display()
            ));
        }
        Some(canonical(&op.destination)?)
    };

    for source in &op.sources {
        rejects_parent_traversal(source)?;
        let meta =
            fs::symlink_metadata(source).map_err(|e| format!("{}: {e}", source.display()))?;
        if source.file_name().is_none() {
            return Err(format!("Ruta sin nombre: {}", source.display()));
        }
        if op.kind == OperationKind::Copy && meta.file_type().is_symlink() {
            return Err(format!(
                "Enlaces simbólicos no soportados al copiar: {}",
                source.display()
            ));
        }
        if let Some(dest_canon) = &destination {
            let source_canon = canonical(source)?;
            // Impide copiar/mover un elemento sobre sí mismo o dentro de sí mismo
            // (incluye alias por symlink en el origen o en el destino).
            if dest_canon == &source_canon || dest_canon.starts_with(&source_canon) {
                return Err(format!(
                    "El destino está dentro del origen o es el propio origen: {}",
                    source.display()
                ));
            }
            let target = op.destination.join(
                source
                    .file_name()
                    .ok_or_else(|| format!("Ruta sin nombre: {}", source.display()))?,
            );
            if let Ok(target_meta) = fs::symlink_metadata(&target) {
                let target_canon = canonical(&target)?;
                if source_canon == target_canon || target_canon.starts_with(&source_canon) {
                    return Err(format!(
                        "Origen y destino son el mismo elemento: {} → {}",
                        source.display(),
                        target.display()
                    ));
                }
                if target_meta.is_symlink() {
                    return Err(format!(
                        "El destino es un enlace simbólico: {}",
                        target.display()
                    ));
                }
                if op.kind == OperationKind::Copy && target_meta.is_dir() && meta.is_file() {
                    return Err(format!(
                        "El destino ya es un directorio: {}",
                        target.display()
                    ));
                }
            }
        }
    }
    Ok(destination)
}

/// Construye el plan. Devuelve error si no hay fuentes, si alguna no existe o si
/// hay navegación al padre, alias origen-destino o enlaces no soportados.
/// Los directorios se recorren de forma recursiva y se crean antes que sus hijos.
pub fn plan(op: &Operation) -> Result<Vec<PlannedAction>, String> {
    validate_operation(op)?;

    let mut actions = Vec::new();
    for source in &op.sources {
        let meta =
            fs::symlink_metadata(source).map_err(|e| format!("{}: {e}", source.display()))?;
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

fn plan_copy_dir(
    source: &Path,
    target: &Path,
    actions: &mut Vec<PlannedAction>,
) -> Result<(), String> {
    // No se marca `overwrite`: crear/fusionar un directorio no borra su contenido.
    actions.push(PlannedAction {
        kind: ActionKind::CreateDir,
        from: source.to_path_buf(),
        to: target.to_path_buf(),
        overwrite: false,
    });
    for item in fs::read_dir(source).map_err(|e| format!("{}: {e}", source.display()))? {
        let item = item.map_err(|e| e.to_string())?;
        let file_type = item.file_type().map_err(|e| e.to_string())?;
        if file_type.is_symlink() {
            return Err(format!(
                "Enlaces simbólicos no soportados al copiar: {}",
                item.path().display()
            ));
        }
        let child = item.path();
        let name = child
            .file_name()
            .ok_or_else(|| "entrada sin nombre".to_owned())?;
        let child_target = target.join(name);
        if file_type.is_dir() {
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

/// Copia a un fichero temporal hermano y lo renombra sobre el destino: un fallo
/// a mitad de copia no destruye un destino existente.
fn copy_safely(from: &Path, to: &Path) -> Result<(), String> {
    use std::sync::atomic::{AtomicU64, Ordering};
    static SEQ: AtomicU64 = AtomicU64::new(0);
    let parent = to.parent().unwrap_or_else(|| Path::new("."));
    let tmp = parent.join(format!(
        ".rc-tmp-{}-{}",
        std::process::id(),
        SEQ.fetch_add(1, Ordering::Relaxed)
    ));
    let result = (|| -> std::io::Result<()> {
        fs::copy(from, &tmp)?;
        fs::rename(&tmp, to)?;
        Ok(())
    })();
    if result.is_err() {
        let _ = fs::remove_file(&tmp);
    }
    result.map_err(|e| format!("{} → {}: {e}", from.display(), to.display()))
}

/// Ejecuta una única acción del plan.
/// `allow_overwrite` debe ser `true` solo tras confirmación explícita de los
/// conflictos marcados por `plan`; sin él ninguna acción reemplaza un destino.
pub fn execute_one(action: &PlannedAction, allow_overwrite: bool) -> Result<(), String> {
    match action.kind {
        ActionKind::CreateDir => {
            fs::create_dir_all(&action.to).map_err(|e| format!("{}: {e}", action.to.display()))
        }
        ActionKind::CopyFile => {
            if action.overwrite && !allow_overwrite {
                return Err(format!(
                    "Sobrescritura no confirmada: {}",
                    action.to.display()
                ));
            }
            copy_safely(&action.from, &action.to)
        }
        ActionKind::MoveFile => {
            if action.overwrite && !allow_overwrite {
                return Err(format!(
                    "Sobrescritura no confirmada: {}",
                    action.to.display()
                ));
            }
            if action.to.is_dir() {
                return Err(format!(
                    "El destino es un directorio, no se reemplaza: {}",
                    action.to.display()
                ));
            }
            fs::rename(&action.from, &action.to)
                .map_err(|e| format!("{} → {}: {e}", action.from.display(), action.to.display()))
        }
        ActionKind::DeleteFile => {
            fs::remove_file(&action.from).map_err(|e| format!("{}: {e}", action.from.display()))
        }
        ActionKind::DeleteDir => {
            fs::remove_dir_all(&action.from).map_err(|e| format!("{}: {e}", action.from.display()))
        }
    }
}

/// Ejecuta el plan en orden. Devuelve un resultado por acción.
pub fn execute(actions: &[PlannedAction], allow_overwrite: bool) -> Vec<Result<(), String>> {
    actions
        .iter()
        .map(|action| execute_one(action, allow_overwrite))
        .collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    fn scratch(tag: &str) -> PathBuf {
        let dir = std::env::temp_dir().join(format!(
            "rc-ops-{tag}-{}-{}",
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
    fn copies_a_file_and_overwrites_only_with_confirmation() {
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
        let actions = plan(&op).unwrap();
        assert_eq!(actions.len(), 1);
        assert!(!actions[0].overwrite);
        assert!(execute(&actions, false).iter().all(Result::is_ok));
        assert_eq!(fs::read_to_string(dst.join("src.txt")).unwrap(), "hola");

        fs::write(dst.join("src.txt"), "viejo").unwrap();
        let actions = plan(&op).unwrap();
        assert!(actions[0].overwrite);
        assert!(execute(&actions, false)[0].is_err());
        assert_eq!(fs::read_to_string(dst.join("src.txt")).unwrap(), "viejo");
        assert!(execute(&actions, true).iter().all(Result::is_ok));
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
        let actions = plan(&Operation {
            kind: OperationKind::Copy,
            sources: vec![src],
            destination: dst.clone(),
        })
        .unwrap();
        assert_eq!(actions.len(), 4);
        assert_eq!(actions[0].kind, ActionKind::CreateDir);
        assert!(!actions.iter().any(|a| a.overwrite));
        assert!(execute(&actions, false).iter().all(Result::is_ok));
        assert_eq!(
            fs::read_to_string(dst.join("arbol/sub/b.txt")).unwrap(),
            "b"
        );
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn moves_and_deletes() {
        let dir = scratch("move");
        let src = dir.join("mover.txt");
        let dst = dir.join("d");
        fs::create_dir(&dst).unwrap();
        fs::write(&src, "x").unwrap();
        let actions = plan(&Operation {
            kind: OperationKind::Move,
            sources: vec![src.clone()],
            destination: dst.clone(),
        })
        .unwrap();
        assert!(execute(&actions, false).iter().all(Result::is_ok));
        assert!(!src.exists());
        assert!(dst.join("mover.txt").exists());

        let actions = plan(&Operation {
            kind: OperationKind::Delete,
            sources: vec![dst.join("mover.txt")],
            destination: dir.clone(),
        })
        .unwrap();
        assert_eq!(actions[0].kind, ActionKind::DeleteFile);
        assert!(execute(&actions, false).iter().all(Result::is_ok));
        assert!(!dst.join("mover.txt").exists());
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn rejects_parent_navigation_in_sources_and_destination() {
        let dir = scratch("parent");
        let child = dir.join("hijo");
        fs::create_dir(&child).unwrap();
        for kind in [
            OperationKind::Copy,
            OperationKind::Move,
            OperationKind::Delete,
        ] {
            let op = Operation {
                kind,
                sources: vec![dir.join("hijo").join("..")],
                destination: dir.clone(),
            };
            assert!(plan(&op).is_err(), "{kind:?} debía rechazar '..'");
        }
        let op = Operation {
            kind: OperationKind::Copy,
            sources: vec![dir.join("hijo").join("..")],
            destination: dir.join(".."),
        };
        assert!(plan(&op).is_err());
        assert!(dir.exists());
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn rejects_identity_and_descendant_destination() {
        let dir = scratch("identity");
        let file = dir.join("a.txt");
        let sub = dir.join("sub");
        fs::create_dir(&sub).unwrap();
        fs::write(&file, "contenido").unwrap();
        // Copiar/Mover un archivo a su propio directorio: destino = origen.
        for kind in [OperationKind::Copy, OperationKind::Move] {
            let op = Operation {
                kind,
                sources: vec![file.clone()],
                destination: dir.clone(),
            };
            assert!(plan(&op).is_err(), "{kind:?} debía rechazar identidad");
        }
        // Destino dentro del_origen (directorio).
        let op = Operation {
            kind: OperationKind::Copy,
            sources: vec![dir.clone()],
            destination: sub.clone(),
        };
        assert!(plan(&op).is_err());
        // Alias por symlink: destino apunta al propio directorio.
        let link = dir.join("alias");
        #[cfg(unix)]
        std::os::unix::fs::symlink(&dir, &link).unwrap();
        #[cfg(unix)]
        {
            let op = Operation {
                kind: OperationKind::Copy,
                sources: vec![file.clone()],
                destination: link.clone(),
            };
            assert!(plan(&op).is_err());
            // Enlace simbólico como origen de copia: rechazado.
            let op = Operation {
                kind: OperationKind::Copy,
                sources: vec![link.clone()],
                destination: sub.clone(),
            };
            assert!(plan(&op).is_err());
            // Borrar el enlace borra solo el enlace, no el directorio objetivo.
            let actions = plan(&Operation {
                kind: OperationKind::Delete,
                sources: vec![link],
                destination: dir.clone(),
            })
            .unwrap();
            assert_eq!(actions[0].kind, ActionKind::DeleteFile);
            assert!(execute(&actions, false).iter().all(Result::is_ok));
        }
        assert!(file.exists());
        assert_eq!(fs::read_to_string(&file).unwrap(), "contenido");
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn reports_partial_failures_without_deleting_destination() {
        let dir = scratch("partial");
        let src = dir.join("src");
        let dst = dir.join("dst");
        fs::create_dir_all(&src).unwrap();
        fs::create_dir_all(dst.join("src")).unwrap();
        fs::write(src.join("uno.txt"), "nuevo").unwrap();
        fs::write(dst.join("src").join("uno.txt"), "viejo").unwrap();
        let actions = plan(&Operation {
            kind: OperationKind::Copy,
            sources: vec![src.clone()],
            destination: dst.clone(),
        })
        .unwrap();
        let results = execute(&actions, false);
        assert_eq!(results.iter().filter(|r| r.is_err()).count(), 1);
        assert!(results[0].is_ok()); // CreateDir
        assert!(results[1].is_err()); // CopyFile con conflicto sin confirmar
        assert_eq!(
            fs::read_to_string(dst.join("src").join("uno.txt")).unwrap(),
            "viejo"
        );
        fs::remove_dir_all(dir).ok();
    }
}
