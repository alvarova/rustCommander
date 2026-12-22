//! Estado compartido por los dos paneles (equivalente a `TTOTAL_CMD`).

use crate::config::Config;
use crate::fs::{Entry, SortMode, read_directory};
use std::path::PathBuf;

#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PanelSide {
    #[default]
    Left,
    Right,
}

impl PanelSide {
    pub fn other(self) -> Self {
        match self {
            Self::Left => Self::Right,
            Self::Right => Self::Left,
        }
    }
}

#[derive(Clone, Debug, Default)]
pub struct PanelState {
    pub path: PathBuf,
    pub entries: Vec<Entry>,
    pub selected: Option<usize>,
    pub sort: SortMode,
    pub error: Option<String>,
}

impl PanelState {
    pub fn new(path: PathBuf) -> Self {
        Self {
            path,
            sort: SortMode::Name,
            ..Self::default()
        }
    }

    /// Recarga el panel desde disco; guarda el error para mostrarlo en la UI.
    pub fn refresh(&mut self) {
        match read_directory(&self.path, self.sort) {
            Ok(entries) => {
                self.entries = entries;
                self.selected = None;
                self.error = None;
            }
            Err(e) => {
                self.entries.clear();
                self.selected = None;
                self.error = Some(e.to_string());
            }
        }
    }

    pub fn navigate(&mut self, target: PathBuf) {
        self.path = target;
        self.refresh();
    }

    pub fn selected_entry(&self) -> Option<&Entry> {
        self.selected.and_then(|i| self.entries.get(i))
    }
}

#[derive(Debug)]
pub struct AppState {
    pub left: PanelState,
    pub right: PanelState,
    pub active: PanelSide,
    pub command_line: String,
    pub status: String,
    pub quit: bool,
    pub config: Config,
}

impl AppState {
    pub fn new(left: PathBuf, right: PathBuf) -> Self {
        Self::new_with_config(left, right, Config::default())
    }

    pub fn new_with_config(left: PathBuf, right: PathBuf, config: Config) -> Self {
        let mut app = Self {
            left: PanelState::new(left),
            right: PanelState::new(right),
            active: PanelSide::Left,
            command_line: String::new(),
            status: format!(
                "RustCommander 0.1 — FontQuality={} DarkMode={}",
                config.font_quality, config.dark_mode
            ),
            quit: false,
            config,
        };
        app.left.refresh();
        app.right.refresh();
        app
    }

    pub fn active_panel(&self) -> &PanelState {
        match self.active {
            PanelSide::Left => &self.left,
            PanelSide::Right => &self.right,
        }
    }

    pub fn active_panel_mut(&mut self) -> &mut PanelState {
        match self.active {
            PanelSide::Left => &mut self.left,
            PanelSide::Right => &mut self.right,
        }
    }

    /// Doble clic / Intro sobre una entrada: entra en el directorio o selecciona.
    pub fn activate_selected(&mut self) {
        let side = self.active;
        let entry = self.active_panel().selected_entry().cloned();
        if let Some(entry) = entry {
            let target = entry.path.clone();
            let panel = match side {
                PanelSide::Left => &mut self.left,
                PanelSide::Right => &mut self.right,
            };
            if entry.kind == crate::EntryKind::Directory {
                panel.navigate(target);
                self.status = panel.path.to_string_lossy().into_owned();
            } else {
                self.status = format!("Seleccionado: {}", entry.name);
            }
        }
    }

    pub fn refresh_active(&mut self) {
        self.active_panel_mut().refresh();
    }

    /// Prepara una operación con la selección del panel activo y el directorio
    /// del panel contrario, como hace Total Commander con F5/F6/F8.
    pub fn prepare_operation(&self, kind: crate::OperationKind) -> Option<crate::Operation> {
        let entry = self.active_panel().selected_entry()?;
        // `..` solo navega: nunca puede ser fuente de copiar/mover/borrar.
        if entry.name == ".." {
            return None;
        }
        let destination = match self.active {
            PanelSide::Left => self.right.path.clone(),
            PanelSide::Right => self.left.path.clone(),
        };
        Some(crate::Operation {
            kind,
            sources: vec![entry.path.clone()],
            destination,
        })
    }

    /// Mueve la selección del panel activo de forma circular.
    pub fn move_selection(&mut self, step: i32) {
        let panel = self.active_panel_mut();
        let len = panel.entries.len();
        if len > 0 {
            let current = panel.selected.unwrap_or(0) as i32;
            panel.selected = Some((current + step).rem_euclid(len as i32) as usize);
        }
    }

    /// Ejecuta un comando `cm_*` ya analizado.
    pub fn run_command(&mut self, command: &crate::Command) {
        use crate::Command;
        match command {
            Command::Refresh => {
                self.refresh_active();
                self.status = String::from("cm_Refresh: panel actualizado");
            }
            Command::SwitchPanel => {
                self.active = self.active.other();
                self.status = format!("cm_SwitchPanel: panel {:?}", self.active);
            }
            Command::SelectNext => self.move_selection(1),
            Command::SelectPrevious => self.move_selection(-1),
            Command::Open => self.activate_selected(),
            Command::Clear => self.command_line.clear(),
            Command::Exit => self.quit = true,
            Command::Unknown(name) => {
                self.status = format!("Comando no implementado: {name}");
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn sides_are_opposites() {
        assert_eq!(PanelSide::Left.other(), PanelSide::Right);
        assert_eq!(PanelSide::Right.other(), PanelSide::Left);
    }

    #[test]
    fn runs_internal_commands() {
        use crate::Command;
        let mut app = AppState::new(
            PathBuf::from(env!("CARGO_MANIFEST_DIR")),
            std::env::temp_dir(),
        );
        app.run_command(&Command::SwitchPanel);
        assert_eq!(app.active, PanelSide::Right);
        app.run_command(&Command::Refresh);
        assert!(app.status.contains("cm_Refresh"));
        app.run_command(&Command::Exit);
        assert!(app.quit);
        app.run_command(&Command::Unknown("cm_Whatever".into()));
        assert!(app.status.contains("no implementado"));
    }

    #[test]
    fn app_starts_with_two_loaded_panels() {
        let app = AppState::new(
            PathBuf::from(env!("CARGO_MANIFEST_DIR")),
            std::env::temp_dir(),
        );
        assert!(!app.left.entries.is_empty());
        assert!(!app.right.entries.is_empty());
    }

    #[test]
    fn prepare_operation_rejects_parent_entry_and_uses_other_panel() {
        let base = std::env::temp_dir().join(format!(
            "rc-state-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        let left = base.join("izq");
        let right = base.join("der");
        std::fs::create_dir_all(left.join("sub")).unwrap();
        std::fs::create_dir_all(&right).unwrap();
        std::fs::write(left.join("a.txt"), "a").unwrap();

        let mut app = AppState::new(left.clone(), right.clone());
        // La primera entrada de un panel es siempre `..`.
        assert_eq!(app.left.entries[0].name, "..");
        app.left.selected = Some(0);
        assert!(
            app.prepare_operation(crate::OperationKind::Delete)
                .is_none()
        );
        let index = app
            .left
            .entries
            .iter()
            .position(|e| e.name == "a.txt")
            .unwrap();
        app.left.selected = Some(index);
        let op = app.prepare_operation(crate::OperationKind::Copy).unwrap();
        assert_eq!(op.destination, right);
        assert_eq!(op.sources, vec![left.join("a.txt")]);
        std::fs::remove_dir_all(base).ok();
    }
}
