//! Aplicación eframe: menú, dos paneles, línea de comandos, estado y
//! confirmación de operaciones de archivo.

use crate::{
    panel,
    theme::{self, Icon},
};
use eframe::egui::{self, Key, Modifiers, ThemePreference};
use rc_core::external;
use rc_core::jobs::{self, JobHandle, JobStatus};
use rc_core::{AppState, Operation, OperationKind, PanelSide, PlannedAction};
use std::path::PathBuf;

const COMMAND_LINE_ID: &str = "command-line";
const PROMPT_TEXT_ID: &str = "prompt-text";

fn command_line_id() -> egui::Id {
    egui::Id::NULL.with(COMMAND_LINE_ID)
}

fn prompt_text_id() -> egui::Id {
    egui::Id::NULL.with(PROMPT_TEXT_ID)
}

#[derive(Clone, Copy)]
struct ShortcutKey {
    key: Key,
    modifiers: Modifiers,
    repeat: bool,
    invert: bool,
}

struct ShortcutInput {
    editing: bool,
    keys: Vec<ShortcutKey>,
}

struct PendingOp {
    title: String,
    operation: Operation,
    plan: Vec<PlannedAction>,
    has_conflicts: bool,
    allow_overwrite: bool,
}

enum PromptKind {
    CreateDir,
    Rename(PathBuf),
}

struct Prompt {
    kind: PromptKind,
    text: String,
    error: Option<String>,
}

pub struct CommanderApp {
    pub state: AppState,
    pending: Option<PendingOp>,
    prompt: Option<Prompt>,
    job: Option<JobHandle>,
    job_title: String,
    trash_by_default: bool,
    file_clipboard: Option<(OperationKind, Vec<PathBuf>)>,
    #[cfg(target_os = "linux")]
    tray: Option<crate::desktop::Tray>,
    mask: Option<(PanelSide, bool, String)>,
    /// Filas visibles por lado del último dibujo (paso de PgUp/PgDn).
    visible_rows: [usize; 2],
}

impl CommanderApp {
    pub fn new(state: AppState) -> Self {
        Self {
            state,
            pending: None,
            prompt: None,
            job: None,
            job_title: String::new(),
            trash_by_default: cfg!(target_os = "linux"),
            file_clipboard: None,
            #[cfg(target_os = "linux")]
            tray: None,
            mask: None,
            visible_rows: [0, 0],
        }
    }

    fn menu_bar(&mut self, ui: &mut egui::Ui) {
        ui.horizontal(|ui| {
            ui.set_min_height(30.0);
            ui.visuals_mut().widgets.inactive.bg_stroke = egui::Stroke::NONE;
            ui.visuals_mut().widgets.hovered.bg_stroke = egui::Stroke::NONE;
            ui.visuals_mut().widgets.open.bg_stroke = egui::Stroke::NONE;
            ui.menu_button("Archivo", |ui| {
                if ui.button("Crear carpeta (F7)").clicked() {
                    self.start_create_dir();
                    ui.close();
                }
                if ui.button("Renombrar (Shift+F6)").clicked() {
                    self.start_rename();
                    ui.close();
                }
                ui.separator();
                if ui.button("Copiar (F5)").clicked() {
                    self.prepare(OperationKind::Copy);
                    ui.close();
                }
                if ui.button("Mover (F6)").clicked() {
                    self.prepare(OperationKind::Move);
                    ui.close();
                }
                if ui.button("Borrar (F8)").clicked() {
                    self.prepare(self.delete_kind(false));
                    ui.close();
                }
                ui.separator();
                if ui.button("Salir").clicked() {
                    self.state.quit = true;
                    ui.ctx().send_viewport_cmd(egui::ViewportCommand::Close);
                }
            });
            ui.menu_button("Editar", |ui| {
                if ui.button("Ordenar por extensión").clicked() {
                    let panel = self.state.active_panel_mut();
                    panel.sort = rc_core::SortMode::Extension;
                    panel.refresh();
                    ui.close();
                }
                ui.separator();
                if ui.button("Actualizar panel (Ctrl+R)").clicked() {
                    self.state.refresh_active();
                    self.state.status = String::from("Panel actualizado");
                    ui.close();
                }
                if ui.button("Cambiar panel (Tab)").clicked() {
                    self.switch_panel();
                    ui.close();
                }
                ui.separator();
                if ui.button("Seleccionar todo (Ctrl+A)").clicked() {
                    self.select_all();
                    ui.close();
                }
                if ui.button("Deseleccionar (Escape)").clicked() {
                    self.deselect_all();
                    ui.close();
                }
            });
            ui.menu_button("Comandos", |ui| {
                ui.label("Escribe un comando y pulsa Intro:");
                for name in [
                    "cm_Refresh",
                    "cm_SwitchPanel",
                    "cm_SelectNext",
                    "cm_SelectPrevious",
                    "cm_SelectAll",
                    "cm_SelectNone",
                    "cm_Open",
                    "cm_Clear",
                    "cm_Exit",
                ] {
                    if ui.button(name).clicked() {
                        self.state.command_line = name.to_owned();
                        self.state.status = format!("{name}: pulsa Intro para ejecutar");
                        ui.close();
                    }
                }
            });
            ui.menu_button("Opciones", |ui| {
                ui.checkbox(&mut self.trash_by_default, "Enviar a la papelera con F8");
                ui.label("Tema:");
                let mut theme = self.state.config.dark_mode;
                let changed = ui.radio_value(&mut theme, 0, "Claro").clicked()
                    || ui.radio_value(&mut theme, 1, "Oscuro").clicked()
                    || ui.radio_value(&mut theme, 2, "Del sistema").clicked();
                if changed {
                    self.state.config.dark_mode = theme;
                    let preference = match theme {
                        1 => ThemePreference::Dark,
                        2 => ThemePreference::System,
                        _ => ThemePreference::Light,
                    };
                    ui.ctx().set_theme(preference);
                    self.state.status = format!(
                        "Tema: {}",
                        match theme {
                            1 => "oscuro",
                            2 => "del sistema",
                            _ => "claro",
                        }
                    );
                }
                ui.separator();
                ui.label("INI: RUSTCOMMANDER_CONFIG");
                ui.label("Azul: cursor · Verde: marcados");
            });
            let help = ui.menu_button("Ayuda", |ui| {
                if ui.button("Atajos y comandos").clicked() {
                    self.state.status = String::from(
                        "Tab cambia panel · ↑/↓ navega · Insert/Espacio marca · F7 carpeta · F2 recargar",
                    );
                    ui.close();
                }
                if ui.button("Acerca de").clicked() {
                    self.state.status = format!(
                        "RustCommander 0.1.0 — referencia Total Commander {}",
                        rc_core::REFERENCE_VERSION
                    );
                    ui.close();
                }
            });
            #[cfg(test)]
            ui.data_mut(|data| data.insert_temp(egui::Id::unique("test-help-menu"),help.response.rect));
            #[cfg(not(test))]
            let _ = help;
        });
    }

    fn minimize_to_tray(&mut self, ui: &egui::Ui) {
        #[cfg(target_os = "linux")]
        {
            if self.tray.is_none() {
                match crate::desktop::Tray::start(ui.ctx().clone()) {
                    Ok(tray) => self.tray = Some(tray),
                    Err(error) => self.state.status = error,
                }
            }
        }
        #[cfg(not(target_os = "linux"))]
        {
            let _ = ui;
            self.state.status = "Bandeja disponible solo en Linux".into();
        }
    }

    #[cfg(target_os = "linux")]
    fn poll_tray(&mut self, ctx: &egui::Context) {
        use std::sync::mpsc::TryRecvError;
        let Some(tray) = &mut self.tray else { return };
        match tray.events.try_recv() {
            Ok(message) if message == "ready" => {
                tray.hidden = true;
                ctx.send_viewport_cmd(egui::ViewportCommand::Visible(false));
                ctx.request_repaint();
            }
            Ok(_) | Err(TryRecvError::Disconnected) => {
                if tray.hidden {
                    ctx.send_viewport_cmd(egui::ViewportCommand::Visible(true));
                    ctx.send_viewport_cmd(egui::ViewportCommand::Focus);
                } else {
                    self.state.status =
                        "Bandeja no disponible: habilitá un anfitrión StatusNotifier".into();
                }
                self.tray = None;
            }
            Err(TryRecvError::Empty) => {}
        }
    }

    fn close(&mut self, ui: &egui::Ui) {
        self.state.quit = true;
        ui.ctx().send_viewport_cmd(egui::ViewportCommand::Close);
    }

    fn title_bar(&mut self, ui: &mut egui::Ui) {
        let p = theme::palette(ui);
        let (rect, response) = ui.allocate_exact_size(
            egui::vec2(ui.available_width(), 36.0),
            egui::Sense::click_and_drag(),
        );
        theme::icon(
            ui.painter(),
            egui::Rect::from_center_size(
                egui::pos2(rect.left() + 14.0, rect.center().y),
                egui::Vec2::splat(22.0),
            ),
            Icon::Brand,
            p.text,
        );
        ui.painter().text(
            egui::pos2(rect.left() + 33.0, rect.center().y),
            egui::Align2::LEFT_CENTER,
            "RustCommander v0.1",
            egui::FontId::new(16.0, egui::FontFamily::Name("rc-bold".into())),
            p.text,
        );
        if response.dragged() {
            ui.ctx().send_viewport_cmd(egui::ViewportCommand::StartDrag);
        }
        let maximized = ui.input(|input| input.viewport().maximized.unwrap_or(false));
        if response.double_clicked() {
            ui.ctx()
                .send_viewport_cmd(egui::ViewportCommand::Maximized(!maximized));
        }
        for (i, kind) in [Icon::Close, Icon::Maximize, Icon::Minimize]
            .into_iter()
            .enumerate()
        {
            let center = egui::pos2(rect.right() - 14.0 - i as f32 * 32.0, rect.center().y);
            let button_rect = egui::Rect::from_center_size(center, egui::Vec2::splat(24.0));
            let button = ui.interact(
                button_rect,
                ui.scope_id().with(("window-control", i)),
                egui::Sense::click(),
            );
            ui.painter().circle_filled(
                center,
                11.0,
                if button.hovered() { p.border } else { p.raised },
            );
            theme::icon(ui.painter(), button_rect.shrink(4.0), kind, p.muted);
            if button.clicked() {
                match kind {
                    Icon::Close => self.close(ui),
                    Icon::Maximize => ui
                        .ctx()
                        .send_viewport_cmd(egui::ViewportCommand::Maximized(!maximized)),
                    Icon::Minimize => ui
                        .ctx()
                        .send_viewport_cmd(egui::ViewportCommand::Minimized(true)),
                    _ => {}
                }
            }
        }
    }

    fn toolbar(&mut self, ui: &mut egui::Ui) {
        let ready = self.pending.is_none() && self.prompt.is_none() && self.job.is_none();
        ui.horizontal(|ui| {
            ui.spacing_mut().item_spacing.x = 5.0;
            ui.spacing_mut().interact_size.y = 30.0;
            if theme::tool(ui, Icon::FolderAdd, "Nueva Carpeta", ready).clicked() {
                self.start_create_dir();
            }
            if theme::tool(ui, Icon::Copy, "Copiar", ready).clicked() {
                self.prepare(OperationKind::Copy);
            }
            if theme::tool(ui, Icon::Move, "Mover", ready).clicked() {
                self.prepare(OperationKind::Move);
            }
            if theme::tool(ui, Icon::Delete, "Eliminar", ready).clicked() {
                self.prepare(self.delete_kind(false));
            }
            theme::tool(ui, Icon::Search, "Buscar", false)
                .on_hover_text("Búsqueda no implementada");
            if theme::tool(ui, Icon::Refresh, "Actualizar", true).clicked() {
                self.state.refresh_active();
                self.state.status = "Panel actualizado".into();
            }
            theme::tool(ui, Icon::Terminal, "Terminal", false)
                .on_hover_text("Terminal no implementada");
            ui.separator();
            theme::tool(ui, Icon::Swap, "Dividir / Intercambiar", false)
                .on_hover_text("Dividir/intercambiar no implementado");
        });
    }

    fn footer(&mut self, ui: &mut egui::Ui) {
        ui.spacing_mut().item_spacing.y = 2.0;
        let ready = self.pending.is_none() && self.prompt.is_none() && self.job.is_none();
        let p = theme::palette(ui);
        ui.horizontal(|ui| {
            ui.set_min_height(32.0);
            ui.label("Línea de comandos:");
            egui::Frame::new()
                .fill(p.input)
                .stroke(egui::Stroke::new(1.0, p.border))
                .corner_radius(4)
                .inner_margin(egui::Margin::symmetric(8, 2))
                .show(ui, |ui| {
                    ui.horizontal(|ui| {
                        ui.spacing_mut().interact_size.y = 22.0;
                        ui.colored_label(egui::Color32::from_rgb(110, 185, 175), "$");
                        ui.add_sized(
                            [ui.available_width(), 22.0],
                            egui::TextEdit::singleline(&mut self.state.command_line)
                                .id(command_line_id())
                                .frame(egui::Frame::NONE)
                                .hint_text("[Type command here...]"),
                        );
                    });
                });
        });
        ui.add_space(4.0);
        ui.separator();
        ui.horizontal(|ui| {
            ui.set_min_height(28.0);
            let selected = self
                .state
                .active_panel()
                .marked
                .len()
                .max(usize::from(self.state.active_panel().selected.is_some()));
            let summary = format!(
                "{} elementos • {} seleccionado{} • Panel activo: {}",
                self.state.active_panel().entries.len(),
                selected,
                if selected == 1 { "" } else { "s" },
                if self.state.active == PanelSide::Left {
                    "Izquierdo"
                } else {
                    "Derecho"
                }
            );
            let status = &self.state.status;
            let display = if status.is_empty()
                || status.starts_with("RustCommander")
                || status.starts_with("Panel activo:")
                || status.starts_with("Selección")
            {
                &summary
            } else {
                status
            };
            let width = (ui.available_width() - 640.0).max(90.0);
            let (rect, response) =
                ui.allocate_exact_size(egui::vec2(width, 26.0), egui::Sense::hover());
            theme::text(ui, rect, display, p.muted, 14.0, false);
            response.on_hover_text(status);
            ui.spacing_mut().item_spacing.x = 7.0;
            ui.add_enabled(false, egui::Button::new("F3 Ver"))
                .on_disabled_hover_text("Visor no implementado");
            ui.add_enabled(false, egui::Button::new("F4 Editar"))
                .on_disabled_hover_text("Editor no implementado");
            if ui
                .add_enabled(ready, egui::Button::new("F5 Copiar"))
                .clicked()
            {
                self.prepare(OperationKind::Copy);
            }
            if ui
                .add_enabled(ready, egui::Button::new("F6 Mover"))
                .clicked()
            {
                self.prepare(OperationKind::Move);
            }
            if ui
                .add_enabled(ready, egui::Button::new("F7 Nueva Carpeta"))
                .clicked()
            {
                self.start_create_dir();
            }
            if ui
                .add_enabled(ready, egui::Button::new("F8 Eliminar"))
                .clicked()
            {
                self.prepare(self.delete_kind(false));
            }
            if ui.button("F10 Salir").clicked() {
                self.close(ui);
            }
        });
    }

    fn switch_panel(&mut self) {
        self.state.active = self.state.active.other();
        self.state.status = format!("Panel activo: {:?}", self.state.active);
    }

    fn select_all(&mut self) {
        self.state.active_panel_mut().select_all();
        self.state.status = String::from("Selección marcada: todos");
    }

    fn deselect_all(&mut self) {
        self.state.active_panel_mut().deselect_all();
        self.state.status = String::from("Selección marcada borrada");
    }

    fn start_create_dir(&mut self) {
        if self.pending.is_some() || self.job.is_some() {
            self.state.status = String::from("Cierra el diálogo u operación en curso primero");
            return;
        }
        self.prompt = Some(Prompt {
            kind: PromptKind::CreateDir,
            text: String::new(),
            error: None,
        });
    }

    fn start_rename(&mut self) {
        if self.pending.is_some() || self.job.is_some() {
            self.state.status = String::from("Cierra el diálogo u operación en curso primero");
            return;
        }
        let selected = self.state.active_panel().selected_entry().cloned();
        match selected {
            Some(entry) if entry.name != ".." => {
                self.prompt = Some(Prompt {
                    kind: PromptKind::Rename(entry.path),
                    text: entry.name,
                    error: None,
                });
            }
            _ => self.state.status = String::from("Selecciona un elemento para renombrar"),
        }
    }

    fn delete_kind(&self, inverse: bool) -> OperationKind {
        if self.trash_by_default ^ inverse {
            OperationKind::Trash
        } else {
            OperationKind::Delete
        }
    }

    fn prepare(&mut self, kind: OperationKind) {
        let Some(operation) = self.state.prepare_operation(kind) else {
            self.state.status = String::from("Selecciona un elemento primero");
            return;
        };
        self.prepare_plan(operation);
    }

    fn prepare_plan(&mut self, operation: Operation) {
        let kind = operation.kind;
        match rc_core::ops::plan(&operation) {
            Ok(plan) if plan.is_empty() => {
                self.state.status = String::from("El plan está vacío");
            }
            Ok(plan) => {
                let has_conflicts = plan.iter().any(|action| action.overwrite);
                self.pending = Some(PendingOp {
                    title: format!("{} — {} acción(es)", kind.label(), plan.len()),
                    operation,
                    plan,
                    has_conflicts,
                    allow_overwrite: false,
                });
                if has_conflicts {
                    self.state.status =
                        String::from("Hay destinos existentes: confirma la sobrescritura");
                }
            }
            Err(error) => self.state.status = error,
        }
    }

    /// Abre un archivo con la aplicación asociada del sistema, sin shell.
    fn open_external(&mut self, path: PathBuf) {
        match external::open_command(&path) {
            Ok(mut command) => match command.spawn() {
                Ok(_) => self.state.status = format!("Abierto externamente: {}", path.display()),
                Err(e) => self.state.status = format!("No se pudo abrir {}: {e}", path.display()),
            },
            Err(e) => self.state.status = e,
        }
    }

    /// Ejecuta la línea de comandos y devuelve el foco a los paneles.
    fn submit_command_line(&mut self, ui: &mut egui::Ui) {
        let line = std::mem::take(&mut self.state.command_line);
        if let Some(command) = rc_core::commands::parse(&line) {
            let exit = matches!(command, rc_core::Command::Exit);
            let to_open = self.state.run_command(&command);
            if exit {
                ui.ctx().send_viewport_cmd(egui::ViewportCommand::Close);
            }
            if let Some(path) = to_open {
                self.open_external(path);
            }
        }
        ui.memory_mut(|m| m.surrender_focus(command_line_id()));
    }

    fn mask_dialog(&mut self, ui: &egui::Ui) {
        let Some((side, add, mask)) = &mut self.mask else {
            return;
        };
        let mut apply = false;
        let mut open = true;
        let mut cancel = false;
        egui::Window::new(if *add {
            "Ampliar selección"
        } else {
            "Reducir selección"
        })
        .open(&mut open)
        .collapsible(false)
        .show(ui.ctx(), |ui| {
            ui.label("Máscara (* y ?)");
            ui.text_edit_singleline(mask);
            apply = ui.button("Aplicar").clicked();
            if ui.button("Cancelar").clicked() || ui.input(|i| i.key_pressed(Key::Escape)) {
                cancel = true;
            }
        });
        if apply && !cancel {
            let panel = match side {
                PanelSide::Left => &mut self.state.left,
                PanelSide::Right => &mut self.state.right,
            };
            for (i, entry) in panel.entries.iter().enumerate() {
                if entry.name != ".." && matches_mask(mask, &entry.name) {
                    if *add {
                        panel.marked.insert(i);
                    } else {
                        panel.marked.remove(&i);
                    }
                }
            }
        }
        if apply || cancel || !open || ui.input(|i| i.key_pressed(Key::Escape)) {
            self.mask = None;
        }
    }

    // eframe consume Ctrl+V antes de la UI si no encuentra texto; recibir la
    // tecla cruda en Linux y traducirla solo cuando realmente se edita texto.
    #[cfg(target_os = "linux")]
    fn text_clipboard(&self, ui: &egui::Ui) {
        if self.prompt.is_none()
            && self.mask.is_none()
            && ui.memory(|m| m.focused()) != Some(command_line_id())
        {
            return;
        }
        ui.input_mut(|input| {
            for event in &mut input.events {
                let egui::Event::Key {
                    key,
                    modifiers,
                    pressed: true,
                    ..
                } = event
                else {
                    continue;
                };
                if !modifiers.matches_exact(Modifiers::CTRL) {
                    continue;
                }
                match key {
                    Key::C => *event = egui::Event::Copy,
                    Key::X => *event = egui::Event::Cut,
                    Key::V => {
                        if let Some(text) = crate::desktop::paste_text() {
                            *event = egui::Event::Paste(text);
                        }
                    }
                    _ => {}
                }
            }
        });
    }

    /// Reservar los eventos antes de dibujar widgets: Tab/flechas no deben
    /// activar la navegación de foco de egui además de la del administrador.
    fn take_shortcuts(&self, ui: &mut egui::Ui) -> ShortcutInput {
        let editing = ui.memory(|m| m.focused()) == Some(command_line_id());
        let mut keys = Vec::new();
        if self.pending.is_some()
            || self.prompt.is_some()
            || self.job.is_some()
            || self.mask.is_some()
            || egui::Popup::is_any_open(ui.ctx())
        {
            return ShortcutInput { editing, keys };
        }
        ui.input_mut(|input| {
            input.events.retain(|event| {
                if !editing && matches!(event, egui::Event::Text(text) if text == "*") {
                    keys.push(ShortcutKey {
                        key: Key::Insert,
                        modifiers: Modifiers::NONE,
                        repeat: false,
                        invert: true,
                    });
                    return false;
                }
                let egui::Event::Key {
                    key,
                    pressed: true,
                    repeat,
                    modifiers,
                    ..
                } = event
                else {
                    return true;
                };
                let handled = if editing {
                    matches!(key, Key::Enter | Key::Escape)
                        && modifiers.matches_exact(Modifiers::NONE)
                } else {
                    match key {
                        Key::R
                        | Key::A
                        | Key::U
                        | Key::C
                        | Key::X
                        | Key::V
                        | Key::ArrowLeft
                        | Key::ArrowRight
                        | Key::F3
                        | Key::F4 => modifiers.matches_exact(Modifiers::CTRL),
                        Key::F5 | Key::F6 | Key::F8 | Key::Backspace => {
                            modifiers.matches_exact(Modifiers::CTRL)
                                || modifiers.matches_exact(Modifiers::SHIFT)
                                || modifiers.matches_exact(Modifiers::NONE)
                        }
                        Key::ArrowDown
                        | Key::ArrowUp
                        | Key::PageDown
                        | Key::PageUp
                        | Key::Home
                        | Key::End => {
                            modifiers.matches_exact(Modifiers::NONE)
                                || modifiers.matches_exact(Modifiers::SHIFT)
                        }
                        Key::Escape => {
                            modifiers.matches_exact(Modifiers::NONE)
                                || modifiers.matches_exact(Modifiers::SHIFT)
                        }
                        Key::Tab
                        | Key::Enter
                        | Key::Insert
                        | Key::Space
                        | Key::Plus
                        | Key::Minus
                        | Key::F2
                        | Key::F7
                        | Key::F10 => modifiers.matches_exact(Modifiers::NONE),
                        _ => false,
                    }
                };
                if handled {
                    keys.push(ShortcutKey {
                        key: *key,
                        modifiers: *modifiers,
                        repeat: *repeat,
                        invert: false,
                    });
                }
                !handled
            });
        });
        if !editing && !keys.is_empty() {
            // El foco se planifica al comenzar el pase, antes de consumir eventos.
            ui.memory_mut(|m| m.move_focus(egui::FocusDirection::None));
        }
        ShortcutInput { editing, keys }
    }

    /// Paso de PgUp/PgDn: las filas visibles del lado indicado en el dibujo.
    fn page_step(&self, side: PanelSide) -> i32 {
        let rows = match side {
            PanelSide::Left => self.visible_rows[0],
            PanelSide::Right => self.visible_rows[1],
        };
        i32::try_from(rows.max(1)).unwrap_or(i32::MAX)
    }

    fn shortcuts(&mut self, ui: &mut egui::Ui, input: ShortcutInput) {
        for ShortcutKey {
            key,
            modifiers,
            repeat,
            invert,
        } in input.keys
        {
            if self.pending.is_some()
                || self.prompt.is_some()
                || self.job.is_some()
                || self.mask.is_some()
                || egui::Popup::is_any_open(ui.ctx())
            {
                break;
            }
            // Solo flechas y PgUp/PgDn admiten repetición. Consumimos también
            // los repeats ignorados de Tab para que no activen otros widgets.
            if repeat
                && !matches!(
                    key,
                    Key::ArrowDown | Key::ArrowUp | Key::PageDown | Key::PageUp
                )
            {
                continue;
            }
            if input.editing || ui.memory(|m| m.focused()) == Some(command_line_id()) {
                match key {
                    Key::Escape => ui.memory_mut(|m| m.surrender_focus(command_line_id())),
                    Key::Enter => self.submit_command_line(ui),
                    _ => {}
                }
                continue;
            }
            // Procesar cada evento en orden: una ráfaga ↓, Tab, ↓ no se agrega
            // ni se aplica entera al panel que resulte activo al final del frame.
            match key {
                Key::Escape if modifiers.shift => self.minimize_to_tray(ui),
                Key::Escape => self.deselect_all(),
                Key::End if modifiers.shift => {
                    self.state.active_panel_mut().toggle_mark_step(i32::MAX);
                }
                Key::Home if modifiers.shift => {
                    self.state.active_panel_mut().toggle_mark_step(i32::MIN);
                }
                Key::Home | Key::End => {
                    let p = self.state.active_panel_mut();
                    p.selected = p
                        .entries
                        .len()
                        .checked_sub(1)
                        .map(|last| if key == Key::Home { 0 } else { last });
                }
                Key::Backspace => {
                    let p = self.state.active_panel_mut();
                    let absolute = std::path::absolute(&p.path).ok();
                    let base = absolute.as_deref().unwrap_or(&p.path);
                    let target = if modifiers.ctrl {
                        base.ancestors().filter(|p| p.has_root()).last()
                    } else {
                        base.parent()
                    };
                    if let Some(path) = target.map(PathBuf::from) {
                        p.navigate(path);
                    }
                }
                Key::U => {
                    let left = self.state.left.path.clone();
                    let right = self.state.right.path.clone();
                    self.state.left.navigate(right);
                    self.state.right.navigate(left);
                }
                Key::ArrowLeft | Key::ArrowRight => {
                    let path = self.state.active_panel().path.clone();
                    match self.state.active {
                        PanelSide::Left => self.state.right.navigate(path),
                        PanelSide::Right => self.state.left.navigate(path),
                    }
                }
                Key::Plus | Key::Minus => {
                    self.mask = Some((self.state.active, key == Key::Plus, "*".into()))
                }
                Key::Insert if invert => {
                    let p = self.state.active_panel_mut();
                    for (i, entry) in p.entries.iter().enumerate() {
                        if entry.name != ".." && !p.marked.remove(&i) {
                            p.marked.insert(i);
                        }
                    }
                }
                Key::F3 | Key::F4 | Key::F5 | Key::F6 if modifiers.ctrl => {
                    let p = self.state.active_panel_mut();
                    p.sort = match key {
                        Key::F3 => rc_core::SortMode::Name,
                        Key::F4 => rc_core::SortMode::Extension,
                        Key::F5 => rc_core::SortMode::Modified,
                        _ => rc_core::SortMode::Size,
                    };
                    p.refresh();
                }
                Key::C | Key::X => {
                    let sources = self.state.active_panel().operation_sources();
                    if !sources.is_empty() {
                        let kind = if key == Key::C {
                            OperationKind::Copy
                        } else {
                            OperationKind::Move
                        };
                        #[cfg(target_os = "linux")]
                        if !cfg!(test) {
                            self.state.status = match crate::desktop::publish(kind, &sources) {
                                Ok(()) => "Archivos en el portapapeles del sistema".into(),
                                Err(error) => error,
                            };
                            continue;
                        }
                        self.file_clipboard = Some((kind, sources));
                        self.state.status = "Selección guardada en el portapapeles interno".into();
                    }
                }
                Key::V => {
                    #[cfg(target_os = "linux")]
                    let clipboard = if cfg!(test) {
                        Ok(self.file_clipboard.clone())
                    } else {
                        crate::desktop::read().map(Some)
                    };
                    #[cfg(not(target_os = "linux"))]
                    let clipboard: Result<_, String> = Ok(self.file_clipboard.clone());
                    match clipboard {
                        Ok(Some((kind, sources))) => self.prepare_plan(Operation {
                            kind,
                            sources,
                            destination: self.state.active_panel().path.clone(),
                        }),
                        Ok(None) => self.state.status = "Portapapeles vacío".into(),
                        Err(error) => self.state.status = error,
                    }
                }
                Key::R | Key::F2 => {
                    self.state.refresh_active();
                    self.state.status = String::from("Panel actualizado");
                }
                Key::A => self.select_all(),
                Key::Tab => self.switch_panel(),
                Key::ArrowDown if modifiers.shift => {
                    self.state.active_panel_mut().toggle_mark_step(1);
                }
                Key::ArrowUp if modifiers.shift => {
                    self.state.active_panel_mut().toggle_mark_step(-1);
                }
                Key::PageDown if modifiers.shift => {
                    let step = self.page_step(self.state.active);
                    self.state.active_panel_mut().toggle_mark_step(step);
                }
                Key::PageUp if modifiers.shift => {
                    let step = self.page_step(self.state.active);
                    self.state.active_panel_mut().toggle_mark_step(-step);
                }
                Key::ArrowDown => self.state.move_selection(1),
                Key::ArrowUp => self.state.move_selection(-1),
                Key::PageDown => {
                    let step = self.page_step(self.state.active);
                    self.state.move_selection(step);
                }
                Key::PageUp => {
                    let step = self.page_step(self.state.active);
                    self.state.move_selection(-step);
                }
                Key::Insert | Key::Space => {
                    self.state.active_panel_mut().toggle_mark();
                }
                Key::F7 => self.start_create_dir(),
                Key::F6 if modifiers.shift => self.start_rename(),
                Key::F5 => self.prepare(OperationKind::Copy),
                Key::F6 if self.state.left.path == self.state.right.path => self.start_rename(),
                Key::F6 => self.prepare(OperationKind::Move),
                Key::F8 => self.prepare(self.delete_kind(modifiers.shift)),
                Key::F10 => self.close(ui),
                Key::Enter => {
                    if self.state.command_line.trim().is_empty() {
                        if let Some(path) = self.state.activate_selected() {
                            self.open_external(path);
                        }
                    } else {
                        self.submit_command_line(ui);
                    }
                }
                _ => {}
            }
        }
    }

    /// Diálogo para crear carpeta (F7) o renombrar (Shift+F6).
    fn prompt_dialog(&mut self, ui: &mut egui::Ui) {
        let Some(prompt) = self.prompt.as_mut() else {
            return;
        };
        let title = match prompt.kind {
            PromptKind::CreateDir => "Crear carpeta (F7)",
            PromptKind::Rename(_) => "Renombrar (Shift+F6)",
        };
        let label = match prompt.kind {
            PromptKind::CreateDir => "Nombre de la nueva carpeta:",
            PromptKind::Rename(_) => "Nuevo nombre:",
        };
        let mut accept = false;
        let mut cancel = false;
        egui::Window::new(title)
            .collapsible(false)
            .resizable(false)
            .show(ui.ctx(), |ui| {
                ui.memory_mut(|m| m.request_focus(prompt_text_id()));
                ui.label(label);
                let response = ui.add_sized(
                    [220.0, 20.0],
                    egui::TextEdit::singleline(&mut prompt.text).id(prompt_text_id()),
                );
                if let Some(error) = &prompt.error {
                    ui.colored_label(egui::Color32::RED, error);
                }
                let enter = response.lost_focus() && ui.input(|i| i.key_pressed(Key::Enter));
                cancel = ui.input(|i| i.key_pressed(Key::Escape));
                ui.horizontal(|ui| {
                    accept = ui.button("Aceptar").clicked() || enter;
                    cancel |= ui.button("Cancelar").clicked();
                });
            });

        if cancel {
            ui.memory_mut(|m| m.surrender_focus(prompt_text_id()));
            self.prompt = None;
            self.state.status = String::from("Diálogo cancelado");
            return;
        }
        if !accept {
            return;
        }
        let Some(prompt) = self.prompt.take() else {
            return;
        };
        let rename_source = match prompt.kind {
            PromptKind::CreateDir => None,
            PromptKind::Rename(source) => Some(source),
        };
        let result = match &rename_source {
            Some(source) => rc_core::ops::rename(source, &prompt.text)
                .map(|renamed| format!("Renombrado a: {}", renamed.display())),
            None => rc_core::ops::create_dir(&self.state.active_panel().path, &prompt.text)
                .map(|created| format!("Carpeta creada: {}", created.display())),
        };
        match result {
            Ok(message) => {
                ui.memory_mut(|m| m.surrender_focus(prompt_text_id()));
                self.state.refresh_active();
                self.state.status = message;
            }
            Err(error) => {
                self.state.status = error.clone();
                let kind = match rename_source {
                    Some(source) => PromptKind::Rename(source),
                    None => PromptKind::CreateDir,
                };
                self.prompt = Some(Prompt {
                    kind,
                    text: prompt.text,
                    error: Some(error),
                });
            }
        }
    }

    fn confirm_dialog(&mut self, ui: &mut egui::Ui) {
        let mut accept = false;
        let mut cancel = false;
        if let Some(pending) = self.pending.as_mut() {
            let title = pending.title.clone();
            let kind = pending.operation.kind.label().to_owned();
            let destination = pending.operation.destination.clone();
            let has_conflicts = pending.has_conflicts;
            let rows: Vec<(String, String)> = pending
                .plan
                .iter()
                .map(|action| {
                    let mark = if action.overwrite {
                        "⚠ sobrescribir · "
                    } else {
                        ""
                    };
                    (
                        format!("{:?}", action.kind),
                        format!(
                            "{mark}{} → {}",
                            action.from.display(),
                            if action.to.as_os_str().is_empty() {
                                "(borrar)".to_owned()
                            } else {
                                action.to.display().to_string()
                            }
                        ),
                    )
                })
                .collect();

            egui::Window::new(title)
                .collapsible(false)
                .resizable(false)
                .show(ui.ctx(), |ui| {
                    ui.label(format!("{kind} hacia {}", destination.display()));
                    if has_conflicts {
                        ui.checkbox(
                            &mut pending.allow_overwrite,
                            "Sobrescribir destinos existentes",
                        );
                    }
                    ui.separator();
                    egui::ScrollArea::vertical()
                        .max_height(260.0)
                        .show(ui, |ui| {
                            for (action, paths) in rows {
                                ui.horizontal(|ui| {
                                    ui.label(action);
                                    ui.label(paths);
                                });
                            }
                        });
                    ui.separator();
                    ui.horizontal(|ui| {
                        accept = ui.button("Aceptar").clicked();
                        cancel = ui.button("Cancelar").clicked();
                    });
                });
        }

        if cancel {
            self.pending = None;
            self.state.status = String::from("Operación cancelada");
        }
        if accept && let Some(pending) = self.pending.take() {
            self.job_title = pending.operation.kind.label().to_owned();
            self.job = Some(jobs::spawn(pending.plan.clone(), pending.allow_overwrite));
            self.state.status = format!("{}: operación en curso…", self.job_title);
        }
    }

    /// Sondea el job en segundo plano cada frame sin bloquear la UI.
    fn poll_job(&mut self, ui: &mut egui::Ui) {
        let (cancel_status, finished) = {
            let Some(job) = self.job.as_mut() else {
                return;
            };
            job.poll();
            let progress = job.progress().clone();
            let mut cancel = false;
            egui::Window::new(format!("{} — en curso", self.job_title))
                .collapsible(false)
                .resizable(false)
                .show(ui.ctx(), |ui| {
                    let fraction = if progress.total > 0 {
                        progress.done as f32 / progress.total as f32
                    } else {
                        1.0
                    };
                    ui.add(
                        egui::ProgressBar::new(fraction)
                            .text(format!("{} / {}", progress.done, progress.total)),
                    );
                    if let Some(current) = &progress.current {
                        ui.label(current);
                    }
                    if !progress.errors.is_empty() {
                        ui.colored_label(
                            egui::Color32::RED,
                            format!("{} error(es) hasta ahora", progress.errors.len()),
                        );
                    }
                    cancel = ui.button("Cancelar").clicked();
                });
            if cancel {
                job.cancel();
            }
            (
                cancel.then(|| format!("{}: cancelando…", self.job_title)),
                progress.status != JobStatus::Running,
            )
        };
        if let Some(status) = cancel_status {
            self.state.status = status;
        }
        if finished {
            let mut job = self.job.take().expect("job activo");
            job.join();
            let progress = job.progress().clone();
            self.state.left.refresh();
            self.state.right.refresh();
            self.state.status = match progress.status {
                JobStatus::Completed if progress.errors.is_empty() => {
                    format!(
                        "{}: {} acción(es) completadas",
                        self.job_title, progress.done
                    )
                }
                JobStatus::Completed => format!(
                    "{}: {} de {} acción(es) fallaron ({})",
                    self.job_title,
                    progress.errors.len(),
                    progress.total,
                    progress.errors[0]
                ),
                JobStatus::Cancelled => format!(
                    "{}: cancelada tras {} de {} acción(es)",
                    self.job_title, progress.done, progress.total
                ),
                JobStatus::Running => String::from("Estado de operación desconocido"),
            };
        }
    }
}

impl CommanderApp {
    fn render(&mut self, ui: &mut egui::Ui) {
        #[cfg(target_os = "linux")]
        self.text_clipboard(ui);
        theme::install(ui);
        let shortcuts = self.take_shortcuts(ui);
        let p = theme::palette(ui);
        let bar_frame = |margin| {
            egui::Frame::new()
                .fill(p.raised)
                .stroke(egui::Stroke::new(1.0, p.border))
                .inner_margin(margin)
        };
        egui::Panel::top("title")
            .frame(
                egui::Frame::new()
                    .fill(p.canvas)
                    .stroke(egui::Stroke::new(1.0, p.border))
                    .inner_margin(egui::Margin::symmetric(8, 0)),
            )
            .show(ui, |ui| self.title_bar(ui));
        egui::Panel::top("menu")
            .frame(bar_frame(egui::Margin::symmetric(14, 0)))
            .show(ui, |ui| self.menu_bar(ui));
        egui::Panel::top("toolbar")
            .frame(bar_frame(egui::Margin::symmetric(14, 6)))
            .show(ui, |ui| self.toolbar(ui));
        egui::Panel::bottom("status")
            .frame(bar_frame(egui::Margin::symmetric(14, 5)))
            .show(ui, |ui| self.footer(ui));

        let clicked = egui::CentralPanel::default()
            .frame(
                egui::Frame::new()
                    .fill(p.canvas)
                    .inner_margin(egui::Margin {
                        left: 15,
                        right: 15,
                        top: 14,
                        bottom: 14,
                    }),
            )
            .show(ui, |ui| {
                ui.spacing_mut().item_spacing.x = 14.0;
                ui.columns(2, |columns| {
                    let left = panel::draw(
                        &mut columns[0],
                        &mut self.state.left,
                        PanelSide::Left,
                        self.state.active == PanelSide::Left,
                    );
                    let right = panel::draw(
                        &mut columns[1],
                        &mut self.state.right,
                        PanelSide::Right,
                        self.state.active == PanelSide::Right,
                    );
                    (left, right)
                })
            })
            .inner;
        self.visible_rows = [clicked.0.visible_rows, clicked.1.visible_rows];
        // El clic de selección activa el panel correspondiente para los atajos.
        if clicked.0.row_clicked {
            self.state.active = PanelSide::Left;
        } else if clicked.1.row_clicked {
            self.state.active = PanelSide::Right;
        }
        if let Some(path) = clicked.0.opened_file.or(clicked.1.opened_file) {
            self.open_external(path);
        }

        let before_shortcuts = (
            self.state.left.path.clone(),
            self.state.left.selected,
            self.state.right.path.clone(),
            self.state.right.selected,
        );
        self.shortcuts(ui, shortcuts);
        if before_shortcuts
            != (
                self.state.left.path.clone(),
                self.state.left.selected,
                self.state.right.path.clone(),
                self.state.right.selected,
            )
        {
            // Los paneles ya se dibujaron: revelar el nuevo cursor en el siguiente frame.
            ui.ctx().request_repaint();
        }
        self.mask_dialog(ui);
        self.prompt_dialog(ui);
        self.confirm_dialog(ui);
        self.poll_job(ui);
    }
}

impl eframe::App for CommanderApp {
    #[cfg(target_os = "linux")]
    fn logic(&mut self, ctx: &egui::Context, _frame: &mut eframe::Frame) {
        self.poll_tray(ctx);
    }

    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        self.render(ui);
    }
}

// Máscaras de nombre, no rutas; * coincide con cualquier secuencia y ? con un carácter.
fn matches_mask(mask: &str, name: &str) -> bool {
    let name: Vec<_> = name.chars().collect();
    let mut row = vec![false; name.len() + 1];
    row[0] = true;
    for part in mask.chars() {
        if part == '*' {
            for i in 1..row.len() {
                row[i] |= row[i - 1];
            }
        } else {
            for i in (1..row.len()).rev() {
                row[i] = row[i - 1] && (part == '?' || part == name[i - 1]);
            }
            row[0] = false;
        }
    }
    row[name.len()]
}

#[cfg(test)]
mod tests {
    use super::*;
    use rc_core::{Config, Entry, EntryKind, PanelState};

    #[test]
    fn mask_matches_unicode_and_wildcards() {
        assert!(matches_mask("*.txt", "notas.txt"));
        assert!(matches_mask("?.txt", "ñ.txt"));
        assert!(!matches_mask("*.txt", "notas.md"));
        assert!(!matches_mask("?", ""));
    }

    #[test]
    fn home_end_and_internal_clipboard_target_active_panel() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        key(&ctx, &mut app, Key::End, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(99));
        key(&ctx, &mut app, Key::X, Modifiers::CTRL);
        assert_eq!(
            app.file_clipboard.as_ref().unwrap().1,
            vec![PathBuf::from("/fixture/left/file-099.txt")]
        );
        key(&ctx, &mut app, Key::Home, Modifiers::NONE);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        key(&ctx, &mut app, Key::End, Modifiers::NONE);
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(0), Some(99))
        );
    }

    #[test]
    fn backspace_and_ctrl_backspace_navigate_only_the_active_panel() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        let base = std::env::temp_dir().join(format!("rc-backspace-{}", std::process::id()));
        std::fs::create_dir_all(base.join("child")).unwrap();
        app.state.left.navigate(base.join("child"));
        let other = app.state.right.path.clone();
        key(&ctx, &mut app, Key::Backspace, Modifiers::NONE);
        assert_eq!(app.state.left.path, base);
        key(&ctx, &mut app, Key::Backspace, Modifiers::CTRL);
        assert_eq!(
            app.state.left.path,
            base.ancestors().filter(|p| p.has_root()).last().unwrap()
        );
        assert_eq!(app.state.right.path, other);
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn shifted_delete_selects_opposite_policy() {
        let mut app = fixture();
        app.trash_by_default = true;
        assert_eq!(app.delete_kind(false), OperationKind::Trash);
        assert_eq!(app.delete_kind(true), OperationKind::Delete);
        app.trash_by_default = false;
        assert_eq!(app.delete_kind(false), OperationKind::Delete);
        assert_eq!(app.delete_kind(true), OperationKind::Trash);
    }

    fn fixture() -> CommanderApp {
        let make_panel = |path: &str| PanelState {
            path: PathBuf::from(path),
            entries: (0..100)
                .map(|i| Entry {
                    name: format!("file-{i:03}.txt"),
                    path: PathBuf::from(path).join(format!("file-{i:03}.txt")),
                    kind: EntryKind::File,
                    size: i as u64,
                    modified: None,
                })
                .collect(),
            selected: Some(0),
            ..Default::default()
        };
        CommanderApp::new(AppState {
            left: make_panel("/fixture/left"),
            right: make_panel("/fixture/right"),
            active: PanelSide::Left,
            command_line: String::new(),
            status: String::new(),
            quit: false,
            config: Config::default(),
        })
    }

    fn frame(ctx: &egui::Context, app: &mut CommanderApp, events: Vec<egui::Event>) {
        let mut output = ctx.run_ui(
            egui::RawInput {
                screen_rect: Some(egui::Rect::from_min_size(
                    egui::Pos2::ZERO,
                    egui::vec2(1120.0, 720.0),
                )),
                events,
                ..Default::default()
            },
            |ui| app.render(ui),
        );
        output.textures_delta.clear();
    }

    fn key(ctx: &egui::Context, app: &mut CommanderApp, key: Key, modifiers: Modifiers) {
        for pressed in [true, false] {
            frame(
                ctx,
                app,
                vec![egui::Event::Key {
                    key,
                    physical_key: None,
                    pressed,
                    repeat: false,
                    modifiers,
                }],
            );
        }
    }

    fn ready(ctx: &egui::Context, app: &mut CommanderApp) {
        for _ in 0..3 {
            frame(ctx, app, vec![]);
        }
    }

    #[test]
    fn tab_and_arrows_keep_independent_panel_cursors() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        for _ in 0..5 {
            key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        }
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(5), Some(0))
        );
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.state.active, PanelSide::Right);
        assert_ne!(ctx.memory(|m| m.focused()), Some(command_line_id()));
        for _ in 0..5 {
            key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        }
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(5), Some(5))
        );
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.state.active, PanelSide::Left);
        for _ in 0..5 {
            key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        }
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(10), Some(5))
        );
    }

    #[test]
    fn page_keys_move_by_visible_rows_clamp_and_keep_panels_independent() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        let step = app.visible_rows[0];
        assert!(step > 1, "la ventana de test debe mostrar varias filas");

        key(&ctx, &mut app, Key::PageDown, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(step));
        assert_eq!(app.state.right.selected, Some(0));
        key(&ctx, &mut app, Key::PageDown, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(2 * step));
        key(&ctx, &mut app, Key::PageUp, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(step));
        key(&ctx, &mut app, Key::PageUp, Modifiers::NONE);
        key(&ctx, &mut app, Key::PageUp, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(0));

        key(&ctx, &mut app, Key::End, Modifiers::NONE);
        key(&ctx, &mut app, Key::PageDown, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(99));
        key(&ctx, &mut app, Key::PageUp, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(99 - step));

        // La repetición de PgDn también salta una página (como las flechas).
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Key {
                key: Key::PageDown,
                physical_key: None,
                pressed: true,
                repeat: true,
                modifiers: Modifiers::NONE,
            }],
        );
        assert_eq!(app.state.left.selected, Some(99));

        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        let right_step = app.visible_rows[1];
        key(&ctx, &mut app, Key::PageDown, Modifiers::NONE);
        assert_eq!(app.state.right.selected, Some(right_step));
        assert_eq!(app.state.left.selected, Some(99));
    }

    #[test]
    fn shift_end_and_home_toggle_to_the_list_ends_and_move() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        app.state.left.selected = Some(90);
        app.state.left.marked.insert(95);
        key(&ctx, &mut app, Key::End, Modifiers::SHIFT);
        // 90..=99 alterna por elemento: la 95 estaba marcada y se desmarca.
        let expected: std::collections::BTreeSet<usize> = (90..=99).filter(|&i| i != 95).collect();
        assert_eq!(app.state.left.marked, expected);
        assert_eq!(app.state.left.selected, Some(99));
        // Ya en la última fila, Shift+End solo la alterna a ella.
        key(&ctx, &mut app, Key::End, Modifiers::SHIFT);
        assert!(!app.state.left.is_marked(99));
        assert_eq!(app.state.left.selected, Some(99));

        app.state.left.selected = Some(5);
        app.state.left.marked.insert(2);
        key(&ctx, &mut app, Key::Home, Modifiers::SHIFT);
        // 0..=5 alterna por elemento: la 2 estaba marcada y se desmarca;
        // el tramo 90..98 del paso anterior queda intacto.
        let expected: std::collections::BTreeSet<usize> = (0..=5)
            .filter(|&i| i != 2)
            .chain((90..=98).filter(|&i| i != 95))
            .collect();
        assert_eq!(app.state.left.marked, expected);
        assert_eq!(app.state.left.selected, Some(0));
        // Ya en la primera fila, Shift+Home solo la alterna a ella.
        key(&ctx, &mut app, Key::Home, Modifiers::SHIFT);
        assert!(!app.state.left.is_marked(0));
        assert_eq!(app.state.left.selected, Some(0));
        assert!(app.state.right.marked.is_empty());
        assert_eq!(app.state.right.selected, Some(0));
    }

    fn real_dirs(tag: &str) -> (PathBuf, PathBuf, PathBuf) {
        let base = std::env::temp_dir().join(format!(
            "rc005-{tag}-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        let left = base.join("left");
        let right = base.join("right");
        std::fs::create_dir_all(&left).unwrap();
        std::fs::create_dir_all(&right).unwrap();
        (base, left, right)
    }

    #[test]
    fn shift_arrows_toggle_origin_row_and_move() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::SHIFT);
        assert_eq!(
            app.state.left.marked.iter().copied().collect::<Vec<_>>(),
            vec![0]
        );
        assert_eq!(app.state.left.selected, Some(1));
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::SHIFT);
        assert_eq!(
            app.state.left.marked.iter().copied().collect::<Vec<_>>(),
            vec![0, 1]
        );
        assert_eq!(app.state.left.selected, Some(2));
        key(&ctx, &mut app, Key::ArrowUp, Modifiers::SHIFT);
        assert_eq!(
            app.state.left.marked.iter().copied().collect::<Vec<_>>(),
            vec![0, 1, 2]
        );
        assert_eq!(app.state.left.selected, Some(1));
        // La fila 1 está marcada: Shift+↓ la desmarca al salir de ella.
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::SHIFT);
        assert_eq!(
            app.state.left.marked.iter().copied().collect::<Vec<_>>(),
            vec![0, 2]
        );
        assert_eq!(app.state.left.selected, Some(2));
        assert!(app.state.right.marked.is_empty());
        assert_eq!(app.state.right.selected, Some(0));
    }

    #[test]
    fn shift_pages_toggle_visible_group_and_move() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        let step = app.visible_rows[0];
        assert!(step > 1);
        key(&ctx, &mut app, Key::PageDown, Modifiers::SHIFT);
        assert_eq!(app.state.left.marked.len(), step);
        assert_eq!(app.state.left.selected, Some(step));
        key(&ctx, &mut app, Key::PageDown, Modifiers::SHIFT);
        assert_eq!(app.state.left.marked.len(), 2 * step);
        assert_eq!(app.state.left.selected, Some(2 * step));
        key(&ctx, &mut app, Key::PageUp, Modifiers::SHIFT);
        let expected: std::collections::BTreeSet<usize> = (0..=step).chain([2 * step]).collect();
        assert_eq!(app.state.left.marked, expected);
        assert_eq!(app.state.left.selected, Some(step));
        // En la última fila el grupo se reduce a ella y el cursor no pasa.
        key(&ctx, &mut app, Key::End, Modifiers::NONE);
        key(&ctx, &mut app, Key::PageDown, Modifiers::SHIFT);
        assert!(app.state.left.is_marked(99));
        assert_eq!(app.state.left.selected, Some(99));
        assert!(app.state.right.marked.is_empty());
    }

    #[test]
    fn ctrl_u_swaps_paths_and_ctrl_arrows_replicate_active_path() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("swap");
        let other = base.join("other");
        std::fs::create_dir_all(&other).unwrap();
        std::fs::write(left.join("a.txt"), "a").unwrap();
        std::fs::write(right.join("b.txt"), "b").unwrap();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        ready(&ctx, &mut app);
        key(&ctx, &mut app, Key::U, Modifiers::CTRL);
        assert_eq!(app.state.left.path, right);
        assert_eq!(app.state.right.path, left);
        assert_eq!(app.state.left.entries[1].name, "b.txt");
        app.state.right.navigate(other.clone());
        key(&ctx, &mut app, Key::ArrowRight, Modifiers::CTRL);
        assert_eq!(app.state.right.path, right);
        assert_eq!(app.state.left.path, right);
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn f2_and_ctrl_r_reload_active_panel_only() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("reload");
        std::fs::write(left.join("a.txt"), "a").unwrap();
        std::fs::write(right.join("r.txt"), "r").unwrap();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        ready(&ctx, &mut app);
        std::fs::write(left.join("b.txt"), "b").unwrap();
        app.state.left.selected = Some(1);
        key(&ctx, &mut app, Key::F2, Modifiers::NONE);
        let names: Vec<_> = app
            .state
            .left
            .entries
            .iter()
            .map(|e| e.name.clone())
            .collect();
        assert_eq!(names, vec!["..", "a.txt", "b.txt"]);
        assert_eq!(app.state.left.selected, None);
        std::fs::remove_file(left.join("a.txt")).unwrap();
        key(&ctx, &mut app, Key::R, Modifiers::CTRL);
        let names: Vec<_> = app
            .state
            .left
            .entries
            .iter()
            .map(|e| e.name.clone())
            .collect();
        assert_eq!(names, vec!["..", "b.txt"]);
        assert_eq!(app.state.right.entries[1].name, "r.txt");
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn plus_and_minus_open_mask_dialog_and_escape_cancels() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        key(&ctx, &mut app, Key::Plus, Modifiers::NONE);
        assert_eq!(app.mask, Some((PanelSide::Left, true, "*".to_string())));
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(0));
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert_eq!(app.mask, None);
        assert!(app.state.left.marked.is_empty());
        key(&ctx, &mut app, Key::Minus, Modifiers::NONE);
        assert_eq!(app.mask, Some((PanelSide::Left, false, "*".to_string())));
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert_eq!(app.mask, None);
    }

    #[test]
    fn asterisk_text_inverts_active_panel_marks() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        for expected in [100, 0] {
            frame(&ctx, &mut app, vec![egui::Event::Text("*".into())]);
            assert_eq!(app.state.left.marked.len(), expected);
            assert!(app.state.right.marked.is_empty());
        }
    }

    #[test]
    fn ctrl_number_keys_sort_active_panel() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("sort");
        std::fs::write(left.join("b.md"), "x").unwrap();
        std::fs::write(left.join("a.txt"), "xxx").unwrap();
        std::fs::write(left.join("c.txt"), "xx").unwrap();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        ready(&ctx, &mut app);
        // entries[0] es siempre `..`.
        key(&ctx, &mut app, Key::F3, Modifiers::CTRL);
        assert_eq!(app.state.left.sort, rc_core::SortMode::Name);
        assert_eq!(app.state.left.entries[1].name, "a.txt");
        key(&ctx, &mut app, Key::F4, Modifiers::CTRL);
        assert_eq!(app.state.left.sort, rc_core::SortMode::Extension);
        assert_eq!(app.state.left.entries[1].name, "b.md");
        key(&ctx, &mut app, Key::F6, Modifiers::CTRL);
        assert_eq!(app.state.left.sort, rc_core::SortMode::Size);
        assert_eq!(app.state.left.entries[1].name, "a.txt");
        key(&ctx, &mut app, Key::F5, Modifiers::CTRL);
        assert_eq!(app.state.left.sort, rc_core::SortMode::Modified);
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn enter_into_directory_navigates_active_panel() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("enter");
        std::fs::create_dir_all(left.join("sub")).unwrap();
        std::fs::write(left.join("sub").join("inner.txt"), "x").unwrap();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        ready(&ctx, &mut app);
        let sub = app
            .state
            .left
            .entries
            .iter()
            .position(|e| e.name == "sub")
            .unwrap();
        app.state.left.selected = Some(sub);
        key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
        assert_eq!(app.state.left.path, left.join("sub"));
        assert_eq!(app.state.left.entries[1].name, "inner.txt");
        assert_eq!(app.state.right.path, right);
        std::fs::remove_dir_all(base).unwrap();
    }

    fn click(ctx: &egui::Context, app: &mut CommanderApp, pos: egui::Pos2) {
        frame(ctx, app, vec![egui::Event::PointerMoved(pos)]);
        for pressed in [true, false] {
            frame(
                ctx,
                app,
                vec![egui::Event::PointerButton {
                    pos,
                    button: egui::PointerButton::Primary,
                    pressed,
                    modifiers: Modifiers::NONE,
                }],
            );
        }
    }

    #[test]
    fn tab_after_clicking_a_row_does_not_focus_command_line() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        let pos = ctx
            .data(|d| d.get_temp::<egui::Rect>(panel::row_test_id(PanelSide::Left, 0)))
            .unwrap()
            .center();
        click(&ctx, &mut app, pos);
        for _ in 0..5 {
            key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        }
        assert_eq!(app.state.left.selected, Some(5));
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.state.active, PanelSide::Right);
        assert_ne!(ctx.memory(|m| m.focused()), Some(command_line_id()));
        for _ in 0..5 {
            key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        }
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(5), Some(5))
        );
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        for _ in 0..5 {
            key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        }
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(10), Some(5))
        );
    }

    #[test]
    fn held_tab_does_not_move_widget_focus_or_switch_panel_repeatedly() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        let pos = ctx
            .data(|d| d.get_temp::<egui::Rect>(panel::row_test_id(PanelSide::Left, 0)))
            .unwrap()
            .center();
        click(&ctx, &mut app, pos);
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Key {
                key: Key::Tab,
                physical_key: None,
                pressed: true,
                repeat: false,
                modifiers: Modifiers::NONE,
            }],
        );
        for _ in 0..12 {
            frame(
                &ctx,
                &mut app,
                vec![egui::Event::Key {
                    key: Key::Tab,
                    physical_key: None,
                    pressed: true,
                    repeat: true,
                    modifiers: Modifiers::NONE,
                }],
            );
            assert_eq!(app.state.active, PanelSide::Right);
            assert_ne!(ctx.memory(|m| m.focused()), Some(command_line_id()));
        }
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Key {
                key: Key::Tab,
                physical_key: None,
                pressed: false,
                repeat: false,
                modifiers: Modifiers::NONE,
            }],
        );
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.state.active, PanelSide::Left);
        assert_ne!(ctx.memory(|m| m.focused()), Some(command_line_id()));
    }

    #[test]
    fn tab_must_switch_panels_even_when_egui_next_widget_is_command_line() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        // El widget que precede a la línea de comandos en el orden Tab es Ayuda.
        let pos = ctx
            .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-help-menu")))
            .unwrap()
            .center();
        click(&ctx, &mut app, pos);
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.state.active, PanelSide::Right);
        assert_ne!(ctx.memory(|m| m.focused()), Some(command_line_id()));
    }

    #[test]
    fn buffered_keys_are_routed_in_order_to_the_correct_panel() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        let mut events = vec![];
        for key in [Key::ArrowDown; 5]
            .into_iter()
            .chain([Key::Tab])
            .chain([Key::ArrowDown; 5])
            .chain([Key::Tab])
            .chain([Key::ArrowDown; 5])
        {
            for pressed in [true, false] {
                events.push(egui::Event::Key {
                    key,
                    physical_key: None,
                    pressed,
                    repeat: false,
                    modifiers: Modifiers::NONE,
                });
            }
        }
        frame(&ctx, &mut app, events);
        assert_eq!(app.state.active, PanelSide::Left);
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(10), Some(5))
        );
    }

    #[test]
    fn editing_commands_isolated_and_submit_includes_current_frame_text() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        ctx.memory_mut(|m| m.request_focus(command_line_id()));
        frame(&ctx, &mut app, vec![]);
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        key(&ctx, &mut app, Key::F7, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(0));
        assert!(app.prompt.is_none());
        frame(
            &ctx,
            &mut app,
            vec![
                egui::Event::Text("cm_SelectNext".into()),
                egui::Event::Key {
                    key: Key::Enter,
                    physical_key: None,
                    pressed: true,
                    repeat: false,
                    modifiers: Modifiers::NONE,
                },
            ],
        );
        assert_eq!(app.state.left.selected, Some(1));
        assert_eq!(app.state.right.selected, Some(0));
        assert!(app.state.command_line.is_empty());
        assert_ne!(ctx.memory(|m| m.focused()), Some(command_line_id()));
    }

    #[test]
    fn open_menus_and_dialogs_do_not_route_keys_to_panels() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        let pos = ctx
            .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-help-menu")))
            .unwrap()
            .center();
        click(&ctx, &mut app, pos);
        assert!(egui::Popup::is_any_open(&ctx));
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(0), Some(0))
        );
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert!(!egui::Popup::is_any_open(&ctx));
        key(&ctx, &mut app, Key::F7, Modifiers::NONE);
        assert!(app.prompt.is_some());
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.state.active, PanelSide::Left);
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(0), Some(0))
        );
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert!(app.prompt.is_none());
    }

    #[test]
    fn switching_panels_preserves_distinct_scroll_positions_and_cursors() {
        fn offsets(ctx: &egui::Context) -> Vec<egui::Vec2> {
            let mut values: Vec<_> = ctx.data(|data| {
                data.iter_temp_by_type::<egui::scroll_area::State>()
                    .map(|state| state.clamped_offset())
                    .collect()
            });
            values.sort_by(|a, b| a.y.total_cmp(&b.y));
            values
        }
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        app.state.move_selection(80);
        ready(&ctx, &mut app);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        app.state.move_selection(40);
        ready(&ctx, &mut app);
        let before = offsets(&ctx);
        assert_eq!(before.len(), 2);
        assert!(before[1].y - before[0].y > 100.0);
        for _ in 0..6 {
            key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
            assert_eq!(
                (app.state.left.selected, app.state.right.selected),
                (Some(80), Some(40))
            );
            assert_eq!(offsets(&ctx), before);
        }
    }

    #[test]
    fn arrow_is_applied_once_when_egui_repeats_layout_pass() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        let mut passes = 0;
        let mut output = ctx.run_ui(
            egui::RawInput {
                screen_rect: Some(egui::Rect::from_min_size(
                    egui::Pos2::ZERO,
                    egui::vec2(1120.0, 720.0),
                )),
                events: vec![egui::Event::Key {
                    key: Key::ArrowDown,
                    physical_key: None,
                    pressed: true,
                    repeat: false,
                    modifiers: Modifiers::NONE,
                }],
                ..Default::default()
            },
            |ui| {
                app.render(ui);
                passes += 1;
                if passes == 1 {
                    ui.ctx().request_discard("regression: second layout pass");
                }
            },
        );
        output.textures_delta.clear();
        assert!(passes > 1);
        assert_eq!(app.state.left.selected, Some(1));
        assert_eq!(app.state.right.selected, Some(0));
    }

    #[test]
    fn marking_and_operation_sources_belong_to_the_active_panel() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        key(&ctx, &mut app, Key::Insert, Modifiers::NONE);
        assert!(app.state.left.is_marked(0));
        assert!(app.state.right.marked.is_empty());
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        key(&ctx, &mut app, Key::A, Modifiers::CTRL);
        assert_eq!(app.state.left.marked.len(), 1);
        assert_eq!(app.state.right.marked.len(), 100);
        let op = app.state.prepare_operation(OperationKind::Move).unwrap();
        assert!(op.sources.iter().all(|p| p.starts_with("/fixture/right")));
        assert_eq!(op.destination, PathBuf::from("/fixture/left"));
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert!(app.state.right.marked.is_empty());
        assert_eq!(app.state.left.marked.len(), 1);
    }
}
