//! Estado compartido por los dos paneles (equivalente a `TTOTAL_CMD`).

use crate::config::Config;
use crate::fs::{Entry, SortMode, read_directory_with_hidden};
use std::collections::BTreeSet;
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
    /// Fila bajo el cursor (navegación con ↑/↓).
    pub selected: Option<usize>,
    /// Índices marcados con Insert/Espacio para operaciones sobre varios elementos.
    pub marked: BTreeSet<usize>,
    pub sort: SortMode,
    pub error: Option<String>,
    /// Borrador de la caja de ruta mientras se edita (`None` = sin editar).
    pub path_draft: Option<String>,
    pub filter: String,
    /// Preferencia de sesión; false conserva el listado histórico completo.
    pub hide_hidden: bool,
    #[doc(hidden)]
    pub unfiltered_entries: Option<Vec<Entry>>,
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
    /// El cursor queda en la primera fila (pedido RC-016: siempre arriba).
    pub fn refresh(&mut self) {
        let filter = std::mem::take(&mut self.filter);
        self.unfiltered_entries = None;
        match read_directory_with_hidden(&self.path, self.sort, !self.hide_hidden) {
            Ok(entries) => {
                self.selected = if entries.is_empty() { None } else { Some(0) };
                self.entries = entries;
                self.marked.clear();
                self.error = None;
                self.set_filter(filter);
            }
            Err(e) => {
                self.entries.clear();
                self.selected = None;
                self.marked.clear();
                self.error = Some(e.to_string());
            }
        }
    }

    /// Restricts all cursor and operation indices to visible entries.
    pub fn set_filter(&mut self, filter: String) {
        if filter == self.filter {
            return;
        }
        let selected = self.selected_entry().map(|e| e.path.clone());
        let marked: BTreeSet<_> = self
            .marked
            .iter()
            .filter_map(|&i| self.entries.get(i))
            .map(|e| e.path.clone())
            .collect();
        let all = self
            .unfiltered_entries
            .take()
            .unwrap_or_else(|| std::mem::take(&mut self.entries));
        self.filter = filter;
        if self.filter.is_empty() {
            self.entries = all;
        } else {
            let needle = self.filter.to_lowercase();
            self.entries = all
                .iter()
                .filter(|e| e.name != ".." && e.name.to_lowercase().contains(&needle))
                .cloned()
                .collect();
            self.unfiltered_entries = Some(all);
        }
        self.selected = self
            .entries
            .iter()
            .position(|e| Some(&e.path) == selected.as_ref())
            .or_else(|| (!self.entries.is_empty()).then_some(0));
        self.marked = self
            .entries
            .iter()
            .enumerate()
            .filter(|(_, e)| marked.contains(&e.path))
            .map(|(i, _)| i)
            .collect();
    }

    /// Cambia visibilidad conservando únicamente cursor y marcas aún visibles.
    pub fn set_show_hidden(&mut self, show: bool) {
        if self.hide_hidden != show {
            return;
        }
        let selected = self.selected_entry().map(|e| e.path.clone());
        let marked: BTreeSet<_> = self
            .marked
            .iter()
            .filter_map(|&i| self.entries.get(i))
            .map(|e| e.path.clone())
            .collect();
        self.hide_hidden = !show;
        self.refresh();
        if let Some(index) = self
            .entries
            .iter()
            .position(|e| Some(&e.path) == selected.as_ref())
        {
            self.selected = Some(index);
        }
        self.marked = self
            .entries
            .iter()
            .enumerate()
            .filter(|(_, e)| marked.contains(&e.path))
            .map(|(i, _)| i)
            .collect();
    }

    pub fn navigate(&mut self, target: PathBuf) {
        // El padre sintético de una ruta relativa de un componente es vacío.
        let target = if target.as_os_str().is_empty()
            && self.path.parent().is_some_and(|p| p.as_os_str().is_empty())
            && self.path.file_name().is_some()
        {
            PathBuf::from(".")
        } else {
            target
        };
        // Al volver al padre directo, restaurar por identidad de nombre,
        // no por índice: el orden o el contenido pueden haber cambiado.
        let previous_child = std::path::absolute(&self.path).ok().and_then(|old| {
            let destination = std::path::absolute(&target).ok()?;
            if old.parent() == Some(destination.as_path()) {
                old.file_name().map(|name| name.to_os_string())
            } else {
                None
            }
        });
        self.filter.clear();
        self.path = target;
        self.refresh();
        if let Some(child) = previous_child
            && let Some(index) = self.entries.iter().position(|entry| {
                entry.name != ".." && entry.path.file_name() == Some(child.as_os_str())
            })
        {
            self.selected = Some(index);
        }
    }

    /// Abrir una ubicación escrita sin perder el panel anterior ante un error.
    pub fn navigate_location(&mut self, input: &str) -> Result<(), String> {
        let target = crate::location::resolve(input)?;
        let mut candidate = self.clone();
        candidate.path_draft = None;
        candidate.navigate(target);
        if let Some(error) = candidate.error {
            return Err(format!("No se pudo abrir la ruta: {error}"));
        }
        *self = candidate;
        Ok(())
    }

    pub fn selected_entry(&self) -> Option<&Entry> {
        self.selected.and_then(|i| self.entries.get(i))
    }

    fn is_parent_entry(&self, index: usize) -> bool {
        self.entries
            .get(index)
            .is_some_and(|entry| entry.name == "..")
    }

    /// Marca o desmarca la fila bajo el cursor y avanza al siguiente elemento,
    /// como `Insert`/`Espacio` en Total Commander; `..` nunca se marca.
    /// Devuelve `true` si la fila quedó marcada.
    pub fn toggle_mark(&mut self) -> bool {
        let marked = match self.selected {
            Some(index) if !self.is_parent_entry(index) && index < self.entries.len() => {
                if self.marked.contains(&index) {
                    self.marked.remove(&index);
                    false
                } else {
                    self.marked.insert(index);
                    true
                }
            }
            _ => false,
        };
        self.move_cursor(1);
        marked
    }

    /// Alterna la marca de cada elemento del grupo que parte de la fila bajo
    /// el cursor en la dirección de `step` (Shift+flecha, Shift+PgUp/PgDn) y
    /// luego mueve el cursor el mismo paso. Hacia abajo el grupo es
    /// `[cursor, cursor+paso)`; hacia arriba termina en el cursor:
    /// `[cursor-paso+1, cursor]`. `..` nunca se marca.
    pub fn toggle_mark_step(&mut self, step: i32) {
        let Some(cursor) = self.selected else { return };
        let len = self.entries.len();
        if len == 0 {
            self.selected = None;
            return;
        }
        let cursor = cursor.min(len - 1);
        let magnitude = (step.unsigned_abs() as usize).max(1);
        let range: Vec<usize> = if step >= 0 {
            (cursor..cursor.saturating_add(magnitude).min(len)).collect()
        } else {
            (cursor.saturating_sub(magnitude - 1)..=cursor).collect()
        };
        for index in range {
            if !self.is_parent_entry(index) && !self.marked.remove(&index) {
                self.marked.insert(index);
            }
        }
        self.move_cursor(step);
    }

    /// Mueve el cursor sin sobrepasar la primera ni la última fila.
    pub fn move_cursor(&mut self, step: i32) {
        let Some(last) = self.entries.len().checked_sub(1) else {
            self.selected = None;
            return;
        };
        let current = self.selected.unwrap_or(0).min(last);
        self.selected = Some(current.saturating_add_signed(step as isize).min(last));
    }

    pub fn is_marked(&self, index: usize) -> bool {
        self.marked.contains(&index)
    }

    /// Marca todas las entradas excepto `..`.
    pub fn select_all(&mut self) {
        self.marked = (0..self.entries.len())
            .filter(|&i| !self.is_parent_entry(i))
            .collect();
    }

    pub fn deselect_all(&mut self) {
        self.marked.clear();
    }

    /// Fuentes para copiar/mover/borrar: los elementos marcados si los hay, o la
    /// entrada bajo el cursor. `..` nunca es fuente.
    pub fn operation_sources(&self) -> Vec<PathBuf> {
        if !self.marked.is_empty() {
            return self
                .marked
                .iter()
                .filter(|&&i| !self.is_parent_entry(i))
                .filter_map(|&i| self.entries.get(i))
                .map(|e| e.path.clone())
                .collect();
        }
        self.selected_entry()
            .filter(|e| e.name != "..")
            .map(|e| vec![e.path.clone()])
            .unwrap_or_default()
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

    /// La opción del menú es global a ambos paneles y persiste durante la sesión.
    pub fn set_show_hidden(&mut self, show: bool) {
        self.left.set_show_hidden(show);
        self.right.set_show_hidden(show);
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

    /// Doble clic / Intro sobre una entrada: entra en el directorio o devuelve
    /// la ruta del archivo que la UI debe abrir con la aplicación externa.
    pub fn activate_selected(&mut self) -> Option<PathBuf> {
        let side = self.active;
        let entry = self.active_panel().selected_entry().cloned();
        let entry = entry?;
        let target = entry.path.clone();
        if entry.kind == crate::EntryKind::Directory {
            let panel = match side {
                PanelSide::Left => &mut self.left,
                PanelSide::Right => &mut self.right,
            };
            panel.navigate(target);
            self.status = panel.path.to_string_lossy().into_owned();
            None
        } else {
            self.status = format!("Abriendo externamente: {}", entry.name);
            Some(target)
        }
    }

    pub fn refresh_active(&mut self) {
        self.active_panel_mut().refresh();
    }

    /// Prepara una operación con la selección (marcada o cursor) del panel activo
    /// y el directorio del panel contrario, como hace Total Commander con F5/F6/F8.
    pub fn prepare_operation(&self, kind: crate::OperationKind) -> Option<crate::Operation> {
        let sources = self.active_panel().operation_sources();
        if sources.is_empty() {
            return None;
        }
        let destination = match self.active {
            PanelSide::Left => self.right.path.clone(),
            PanelSide::Right => self.left.path.clone(),
        };
        Some(crate::Operation {
            kind,
            sources,
            destination,
        })
    }

    /// Mueve solo el cursor del panel activo, sin sobrepasar sus extremos.
    pub fn move_selection(&mut self, step: i32) {
        self.active_panel_mut().move_cursor(step);
    }

    /// Ejecuta un comando `cm_*` ya analizado; devuelve la ruta a abrir
    /// externamente si `cm_Open` recayó sobre un archivo.
    pub fn run_command(&mut self, command: &crate::Command) -> Option<PathBuf> {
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
            Command::Open => return self.activate_selected(),
            Command::SelectAll => {
                self.active_panel_mut().select_all();
                self.status = String::from("cm_SelectAll: selección marcada");
            }
            Command::SelectNone => {
                self.active_panel_mut().deselect_all();
                self.status = String::from("cm_SelectNone: selección borrada");
            }
            Command::Clear => self.command_line.clear(),
            Command::Exit => self.quit = true,
            Command::Unknown(name) => {
                self.status = format!("Comando no implementado: {name}");
            }
        }
        None
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn cursor_fixture(len: usize) -> PanelState {
        PanelState {
            entries: (0..len)
                .map(|i| crate::Entry {
                    name: format!("file-{i}"),
                    path: PathBuf::from(format!("/fixture/file-{i}")),
                    kind: crate::EntryKind::File,
                    size: 0,
                    modified: None,
                })
                .collect(),
            ..PanelState::default()
        }
    }

    #[test]
    fn cursor_stops_at_list_boundaries() {
        let mut panel = cursor_fixture(3);
        panel.selected = Some(0);
        for _ in 0..3 {
            panel.move_cursor(-1);
            assert_eq!(panel.selected, Some(0));
        }
        assert_eq!(panel.selected, Some(0));
        panel.move_cursor(1);
        assert_eq!(panel.selected, Some(1));
        panel.move_cursor(1);
        assert_eq!(panel.selected, Some(2));
        for _ in 0..3 {
            panel.move_cursor(1);
            assert_eq!(panel.selected, Some(2));
        }
        assert_eq!(panel.selected, Some(2));
        panel.move_cursor(i32::MIN);
        assert_eq!(panel.selected, Some(0));
        panel.move_cursor(i32::MAX);
        assert_eq!(panel.selected, Some(2));

        let mut empty = cursor_fixture(0);
        empty.move_cursor(1);
        assert_eq!(empty.selected, None);
        let mut single = cursor_fixture(1);
        single.move_cursor(-1);
        single.move_cursor(1);
        assert_eq!(single.selected, Some(0));
    }

    #[test]
    fn marking_last_entry_keeps_cursor_at_the_end() {
        let mut panel = cursor_fixture(3);
        panel.selected = Some(2);
        assert!(panel.toggle_mark());
        assert_eq!(panel.selected, Some(2));
        assert!(panel.is_marked(2));
        assert!(!panel.toggle_mark());
        assert_eq!(panel.selected, Some(2));
    }

    #[test]
    fn toggle_mark_step_alternates_group_from_cursor_and_moves() {
        let mut panel = cursor_fixture(6);
        panel.selected = Some(2);
        panel.toggle_mark_step(1);
        assert_eq!(panel.marked.iter().copied().collect::<Vec<_>>(), vec![2]);
        assert_eq!(panel.selected, Some(3));
        panel.toggle_mark_step(-1);
        // Hacia arriba el grupo termina en el cursor (3): se marca y se baja a 2.
        assert_eq!(panel.marked.iter().copied().collect::<Vec<_>>(), vec![2, 3]);
        assert_eq!(panel.selected, Some(2));
        panel.toggle_mark_step(1);
        // La fila 2 ya estaba marcada: se desmarca.
        assert_eq!(panel.marked.iter().copied().collect::<Vec<_>>(), vec![3]);
        assert_eq!(panel.selected, Some(3));

        // Grupo de «página» hacia abajo y hacia arriba, con mezcla previa.
        let mut panel = cursor_fixture(10);
        panel.selected = Some(1);
        panel.marked.insert(2);
        panel.toggle_mark_step(3);
        assert_eq!(panel.marked.iter().copied().collect::<Vec<_>>(), vec![1, 3]);
        assert_eq!(panel.selected, Some(4));
        panel.toggle_mark_step(-3);
        // Grupo [2..=4]: invierte 2 (marcada), 3 (marcada) y 4 (libre).
        assert_eq!(
            panel.marked.iter().copied().collect::<Vec<_>>(),
            vec![1, 2, 4]
        );
        assert_eq!(panel.selected, Some(1));

        // `..` nunca se marca y el extremo detiene el cursor.
        let mut panel = cursor_fixture(3);
        panel.entries[0].name = "..".into();
        panel.selected = Some(0);
        panel.toggle_mark_step(-5);
        assert!(panel.marked.is_empty());
        assert_eq!(panel.selected, Some(0));
        panel.selected = Some(2);
        panel.toggle_mark_step(5);
        assert_eq!(panel.marked.iter().copied().collect::<Vec<_>>(), vec![2]);
        assert_eq!(panel.selected, Some(2));

        // Pasos extremos (Shift+End / Shift+Home desde la UI).
        let mut panel = cursor_fixture(6);
        panel.selected = Some(2);
        panel.toggle_mark_step(i32::MAX);
        assert_eq!(
            panel.marked.iter().copied().collect::<Vec<_>>(),
            vec![2, 3, 4, 5]
        );
        assert_eq!(panel.selected, Some(5));
        panel.toggle_mark_step(i32::MIN);
        assert_eq!(panel.marked.iter().copied().collect::<Vec<_>>(), vec![0, 1]);
        assert_eq!(panel.selected, Some(0));

        let mut empty = cursor_fixture(0);
        empty.toggle_mark_step(1);
        assert_eq!(empty.selected, None);
    }

    #[test]
    fn panel_state_and_plans_stay_independent_after_switch_and_navigation() {
        fn assert_same(a: &PanelState, b: &PanelState) {
            assert_eq!(a.path, b.path);
            assert_eq!(a.entries, b.entries);
            assert_eq!(a.selected, b.selected);
            assert_eq!(a.marked, b.marked);
            assert_eq!(a.sort, b.sort);
            assert_eq!(a.error, b.error);
        }
        let base = std::env::temp_dir().join(format!(
            "rc-independent-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        let left = base.join("left");
        let right = base.join("right");
        for dir in [&left, &right] {
            std::fs::create_dir_all(dir.join("sub")).unwrap();
            for i in 0..10 {
                std::fs::write(dir.join(format!("file-{i}.txt")), "test").unwrap();
            }
        }
        let mut app = AppState::new(left.clone(), right.clone());
        app.left.sort = SortMode::Size;
        app.left.refresh();
        app.left.selected = Some(5);
        app.left.marked.insert(4);
        app.right.sort = SortMode::Extension;
        app.right.refresh();
        app.right.selected = Some(1);
        let left_before = app.left.clone();
        app.run_command(&crate::Command::SwitchPanel);
        app.move_selection(3);
        app.active_panel_mut().toggle_mark();
        assert_same(&app.left, &left_before);
        for kind in [
            crate::OperationKind::Copy,
            crate::OperationKind::Move,
            crate::OperationKind::Delete,
        ] {
            let plan = app.prepare_operation(kind).unwrap();
            assert!(plan.sources.iter().all(|source| source.starts_with(&right)));
            assert_eq!(plan.destination, left);
        }
        let right_before = app.right.clone();
        app.run_command(&crate::Command::SwitchPanel);
        app.move_selection(5);
        assert_eq!(app.left.selected, Some(10));
        assert_same(&app.right, &right_before);
        let sub = app
            .left
            .entries
            .iter()
            .position(|e| e.name == "sub")
            .unwrap();
        app.left.selected = Some(sub);
        app.activate_selected();
        assert_eq!(app.left.path, left.join("sub"));
        assert_same(&app.right, &right_before);
        app.refresh_active();
        assert_same(&app.right, &right_before);
        app.run_command(&crate::Command::SwitchPanel);
        assert_same(app.active_panel(), &right_before);
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn navigating_to_parent_restores_child_by_name_after_listing_changes() {
        let base = std::env::temp_dir().join(format!(
            "rc-parent-cursor-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        for i in 0..20 {
            std::fs::create_dir_all(base.join(format!("folder-{i:02}"))).unwrap();
        }
        let child = base.join("folder-09");
        let grandchild = child.join("nested");
        std::fs::create_dir_all(&grandchild).unwrap();
        let mut app = AppState::new(base.clone(), base.clone());
        app.left.selected = Some(10);
        assert_eq!(app.left.selected_entry().unwrap().path, child);
        app.activate_selected();
        assert_eq!(app.left.path, child);
        assert_eq!(app.left.selected, Some(0));
        app.left.navigate(grandchild);
        app.left.navigate(child.clone());
        assert_eq!(app.left.selected_entry().unwrap().name, "nested");
        // El índice original ya no corresponde después de insertar otra carpeta.
        std::fs::create_dir(base.join("aaa")).unwrap();
        app.left.selected = Some(0);
        app.activate_selected();
        assert_eq!(app.left.path, base);
        assert_eq!(app.left.selected, Some(11));
        assert_eq!(app.left.selected_entry().unwrap().path, child);
        assert_eq!(app.right.selected, Some(0));
        assert!(app.left.marked.is_empty());

        // Una carpeta desaparecida u oculta no debe producir un índice inválido.
        app.left.navigate(child.clone());
        std::fs::rename(&child, base.join(".hidden")).unwrap();
        app.left.navigate(base.clone());
        assert_eq!(app.left.selected, Some(0));
        app.left.navigate(base.join(".hidden"));
        app.left.set_show_hidden(false);
        app.left.navigate(base.clone());
        assert_eq!(app.left.selected, Some(0));
        app.left.refresh();
        assert_eq!(app.left.selected, Some(0));
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn refresh_places_cursor_on_first_entry() {
        let base = std::env::temp_dir().join(format!(
            "rc-cursor-first-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        std::fs::create_dir_all(&base).unwrap();
        std::fs::write(base.join("a.txt"), "a").unwrap();
        let mut panel = PanelState::new(base.clone());
        assert_eq!(panel.selected, None);
        panel.refresh();
        assert_eq!(panel.selected, Some(0));
        panel.selected = Some(1);
        panel.refresh();
        assert_eq!(panel.selected, Some(0));
        // Ruta inexistente: sin entradas el cursor vuelve a None.
        panel.navigate(base.join("nope"));
        assert_eq!(panel.selected, None);
        assert!(panel.error.is_some());
        std::fs::remove_dir_all(base).unwrap();
    }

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

    #[test]
    fn multiselection_drives_operations_and_never_marks_parent() {
        let base = std::env::temp_dir().join(format!(
            "rc-multi-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        let left = base.join("izq");
        let right = base.join("der");
        std::fs::create_dir_all(&left).unwrap();
        std::fs::create_dir_all(&right).unwrap();
        for name in ["a.txt", "b.txt", "c.txt"] {
            std::fs::write(left.join(name), name).unwrap();
        }
        let mut app = AppState::new(left.clone(), right.clone());
        app.left.selected = Some(0); // `..`
        assert!(!app.left.toggle_mark());
        assert!(app.left.marked.is_empty());

        let a = app
            .left
            .entries
            .iter()
            .position(|e| e.name == "a.txt")
            .unwrap();
        let c = app
            .left
            .entries
            .iter()
            .position(|e| e.name == "c.txt")
            .unwrap();
        app.left.selected = Some(a);
        assert!(app.left.toggle_mark());
        assert_eq!(app.left.selected, Some(a + 1));
        app.left.selected = Some(c);
        assert!(app.left.toggle_mark());
        assert_eq!(app.left.marked.len(), 2);
        assert!(app.left.is_marked(a) && app.left.is_marked(c));

        let op = app.prepare_operation(crate::OperationKind::Copy).unwrap();
        assert_eq!(op.sources, vec![left.join("a.txt"), left.join("c.txt")]);
        assert_eq!(op.destination, right);

        app.left.selected = Some(a);
        assert!(!app.left.toggle_mark());
        assert_eq!(app.left.marked.len(), 1);

        app.run_command(&crate::Command::SelectAll);
        assert_eq!(app.left.marked.len(), 3);
        assert!(!app.left.is_marked(0));
        app.run_command(&crate::Command::SelectNone);
        assert!(app.left.marked.is_empty());
        app.left.refresh();
        assert!(app.left.marked.is_empty());
        std::fs::remove_dir_all(base).ok();
    }

    #[test]
    fn activate_selected_opens_files_externally_and_navigates_directories() {
        let base = std::env::temp_dir().join(format!(
            "rc-open-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        let left = base.join("izq");
        std::fs::create_dir_all(left.join("sub")).unwrap();
        std::fs::write(left.join("a.txt"), "a").unwrap();
        let mut app = AppState::new(left.clone(), std::env::temp_dir());

        let file_idx = app
            .left
            .entries
            .iter()
            .position(|e| e.name == "a.txt")
            .unwrap();
        app.left.selected = Some(file_idx);
        assert_eq!(app.activate_selected(), Some(left.join("a.txt")));
        assert!(app.status.contains("Abriendo externamente"));

        let dir_idx = app
            .left
            .entries
            .iter()
            .position(|e| e.name == "sub")
            .unwrap();
        app.left.selected = Some(dir_idx);
        assert_eq!(app.activate_selected(), None);
        assert_eq!(app.left.path, left.join("sub"));
        std::fs::remove_dir_all(base).ok();
    }
}
