//! Aplicación eframe: menú, dos paneles, línea de comandos, estado y
//! confirmación de operaciones de archivo.

use crate::{
    favorites::FavoritesUi,
    panel,
    theme::{self, Icon},
};
use eframe::egui::{self, Color32, Key, Modifiers, ThemePreference};
use rc_core::external;
use rc_core::jobs::{self, JobHandle, JobStatus};
use rc_core::{AppState, Operation, OperationKind, PanelSide, PlannedAction};
use std::path::PathBuf;

const COMMAND_LINE_ID: &str = "command-line";
const PROMPT_TEXT_ID: &str = "prompt-text";
const MASK_TEXT_ID: &str = "mask-text";

fn command_line_id() -> egui::Id {
    egui::Id::NULL.with(COMMAND_LINE_ID)
}

fn prompt_text_id() -> egui::Id {
    egui::Id::NULL.with(PROMPT_TEXT_ID)
}

fn mask_text_id() -> egui::Id {
    egui::Id::NULL.with(MASK_TEXT_ID)
}

fn terminal_id() -> egui::Id {
    egui::Id::NULL.with("terminal-pane")
}

#[derive(Clone)]
struct ShortcutKey {
    key: Key,
    modifiers: Modifiers,
    repeat: bool,
    invert: bool,
    text: Option<String>,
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
    favorites: FavoritesUi,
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
    /// Foco inicial/cíclico de la confirmación (RC-023): `true` en Aceptar.
    confirm_focus_accept: bool,
    /// Foco del prompt de nombre (RC-023): 0 texto, 1 Aceptar, 2 Cancelar.
    prompt_focus: u8,
    /// Foco del diálogo de máscara (RC-023): 0 texto, 1 Aplicar, 2 Cancelar.
    mask_focus: u8,
    /// Pane de terminal visible a la derecha del pane derecho (RC-016).
    terminal_open: bool,
    terminal_active: bool,
    terminal_reveal: bool,
    term: Option<crate::terminal::TermState>,
    term_error: Option<String>,
    /// Asistente de conexión SSH (RC-025) y montajes sshfs propios.
    connect: crate::connect::ConnectUi,
    ssh_mounts: Vec<PathBuf>,
}

impl CommanderApp {
    pub fn new(state: AppState) -> Self {
        Self {
            state,
            favorites: FavoritesUi::new(if cfg!(test) {
                None
            } else {
                rc_core::favorites::default_path()
            }),
            pending: None,
            prompt: None,
            job: None,
            job_title: String::new(),
            trash_by_default: cfg!(target_os = "linux"),
            file_clipboard: None,
            #[cfg(target_os = "linux")]
            tray: None,
            mask: None,
            confirm_focus_accept: true,
            prompt_focus: 0,
            mask_focus: 0,
            visible_rows: [0, 0],
            terminal_open: false,
            terminal_active: false,
            terminal_reveal: false,
            term: None,
            term_error: None,
            connect: crate::connect::ConnectUi::new(),
            ssh_mounts: Vec::new(),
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
                if ui.button("Conectar por SSH…").clicked() {
                    self.open_connect();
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
            let options = ui.menu_button("Opciones", |ui| {
                let mut show_hidden = !self.state.left.hide_hidden;
                let hidden = ui.checkbox(&mut show_hidden, "Mostrar archivos ocultos");
                #[cfg(test)]
                ui.data_mut(|data| data.insert_temp(egui::Id::unique("test-show-hidden"), hidden.rect));
                if hidden.changed() {
                    self.state.set_show_hidden(show_hidden);
                    self.state.status = if show_hidden {
                        "Archivos ocultos visibles".into()
                    } else {
                        "Archivos ocultos no visibles".into()
                    };
                }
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
            #[cfg(test)]
            ui.data_mut(|data| data.insert_temp(egui::Id::unique("test-options-menu"), options.response.rect));
            #[cfg(not(test))]
            let _ = options;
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
        if !self.ssh_mounts.is_empty() {
            crate::connect::unmount_sshfs_mounts(std::mem::take(&mut self.ssh_mounts));
        }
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
            if theme::tool(ui, Icon::Terminal, "Terminal", true).clicked() {
                if self.terminal_open {
                    self.close_terminal(ui);
                } else {
                    self.terminal_open = true;
                    self.terminal_active = true;
                    self.terminal_reveal = true;
                }
            }
            if theme::tool(ui, Icon::Connect, "SSH", true).clicked() {
                self.open_connect();
            }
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
        // Ciclo Tab: izquierdo → derecho → terminal (si está abierto) → izquierdo.
        if self.terminal_open && self.terminal_active {
            self.terminal_active = false;
            self.state.active = PanelSide::Left;
            self.terminal_reveal = true;
        } else if self.terminal_open && self.state.active == PanelSide::Right {
            self.terminal_active = true;
            self.terminal_reveal = true;
        } else {
            self.state.active = self.state.active.other();
            self.terminal_reveal = self.terminal_open;
        }
        self.state.status = if self.terminal_active {
            "Panel activo: Terminal".to_owned()
        } else {
            format!("Panel activo: {:?}", self.state.active)
        };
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
        self.prompt_focus = 0;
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
                self.prompt_focus = 0;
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
                self.confirm_focus_accept = true;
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
        let focus = self.mask_focus;
        let mut text_clicked = false;
        egui::Window::new(if *add {
            "Ampliar selección"
        } else {
            "Reducir selección"
        })
        .open(&mut open)
        .collapsible(false)
        .show(ui.ctx(), |ui| {
            ui.label("Máscara (* y ?)");
            let response = ui.add(egui::TextEdit::singleline(mask).id(mask_text_id()));
            if focus == 0 {
                ui.memory_mut(|m| m.request_focus(mask_text_id()));
            }
            text_clicked = response.clicked();
            let apply_resp = ui.button("Aplicar");
            let cancel_resp = ui.button("Cancelar");
            if focus == 1 {
                apply_resp.request_focus();
            }
            if focus == 2 {
                cancel_resp.request_focus();
            }
            apply = apply_resp.clicked();
            if cancel_resp.clicked() || ui.input(|i| i.key_pressed(Key::Escape)) {
                cancel = true;
            }
        });
        if text_clicked {
            self.mask_focus = 0;
        }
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
            && !self.favorites.is_open()
            && !ui.memory(|m| {
                [
                    command_line_id(),
                    panel::path_input_id(PanelSide::Left),
                    panel::path_input_id(PanelSide::Right),
                ]
                .contains(&m.focused().unwrap_or(egui::Id::NULL))
            })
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
    fn take_shortcuts(&mut self, ui: &mut egui::Ui) -> ShortcutInput {
        let focused = ui.memory(|m| m.focused());
        let editing_path = focused == Some(panel::path_input_id(PanelSide::Left))
            || focused == Some(panel::path_input_id(PanelSide::Right));
        let editing = focused == Some(command_line_id()) || editing_path;
        let mut keys = Vec::new();
        if self.pending.is_some()
            || self.prompt.is_some()
            || self.job.is_some()
            || self.mask.is_some()
            || self.favorites.is_open()
            || self.connect.is_open()
            || egui::Popup::is_any_open(ui.ctx())
        {
            // RC-023: con un diálogo de botones abierto, Tab/Shift+Tab cicla
            // su foco (Aceptar↔Cancelar en la confirmación; texto→botones
            // en prompt/máscara) en vez de navegar fuera con egui.
            let dialog = if self.pending.is_some() {
                Some(0)
            } else if self.prompt.is_some() {
                Some(1)
            } else if self.mask.is_some() {
                Some(2)
            } else if self.job.is_some() {
                Some(3)
            } else {
                None
            };
            if let Some(dialog) = dialog {
                let mut toggled = false;
                ui.input_mut(|input| {
                    input.events.retain(|event| {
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
                        let forward = *key == Key::Tab && modifiers.matches_exact(Modifiers::NONE);
                        let backward = *key == Key::Tab && modifiers.shift_only();
                        if !forward && !backward {
                            return true;
                        }
                        toggled = true;
                        if !*repeat {
                            match (dialog, forward) {
                                (0, _) => self.confirm_focus_accept = !self.confirm_focus_accept,
                                (1, true) => self.prompt_focus = (self.prompt_focus + 1) % 3,
                                (1, false) => self.prompt_focus = (self.prompt_focus + 2) % 3,
                                (2, true) => self.mask_focus = (self.mask_focus + 1) % 3,
                                (2, false) => self.mask_focus = (self.mask_focus + 2) % 3,
                                _ => {}
                            }
                        }
                        false
                    });
                });
                if toggled {
                    ui.memory_mut(|m| m.move_focus(egui::FocusDirection::None));
                }
            }
            return ShortcutInput { editing, keys };
        }
        // La caja de ruta procesa Enter/Escape al dibujarse: no reservar nada.
        if editing_path {
            return ShortcutInput {
                editing: true,
                keys,
            };
        }
        // Con la terminal enfocada solo se reserva Tab (cicla de pane); el
        // resto de teclas llega tal cual al PTY al dibujarse el pane.
        if self.terminal_active && self.terminal_open {
            ui.input_mut(|input| {
                input.events.retain(|event| {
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
                    let handled = *key == Key::Tab && modifiers.matches_exact(Modifiers::NONE);
                    if handled {
                        keys.push(ShortcutKey {
                            key: *key,
                            modifiers: *modifiers,
                            repeat: *repeat,
                            invert: false,
                            text: None,
                        });
                    }
                    !handled
                });
            });
            if !keys.is_empty() {
                ui.memory_mut(|m| m.move_focus(egui::FocusDirection::None));
            }
            return ShortcutInput {
                editing: true,
                keys,
            };
        }
        ui.input_mut(|input| {
            input.events.retain(|event| {
                if !editing && matches!(event, egui::Event::Text(text) if text == "*") {
                    keys.push(ShortcutKey {
                        key: Key::Insert,
                        modifiers: Modifiers::NONE,
                        repeat: false,
                        invert: true,
                        text: None,
                    });
                    return false;
                }
                if !editing
                    && let egui::Event::Text(text) = event
                    && !text.is_empty()
                    && text.chars().all(char::is_alphanumeric)
                {
                    keys.push(ShortcutKey {
                        key: Key::Insert,
                        modifiers: Modifiers::NONE,
                        repeat: false,
                        invert: false,
                        text: Some(text.clone()),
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
                        Key::F5 | Key::F6 | Key::F8 | Key::Delete | Key::Backspace => {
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
                        text: None,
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
            text,
        } in input.keys
        {
            if self.pending.is_some()
                || self.prompt.is_some()
                || self.job.is_some()
                || self.mask.is_some()
                || self.favorites.is_open()
                || self.connect.is_open()
                || egui::Popup::is_any_open(ui.ctx())
            {
                break;
            }
            if let Some(text) = text {
                if !self.terminal_active && ui.memory(|m| m.focused()) != Some(command_line_id()) {
                    let p = self.state.active_panel_mut();
                    p.set_filter(format!("{}{text}", p.filter));
                }
                continue;
            }
            // Solo flechas y PgUp/PgDn admiten repetición. Consumimos también
            // los repeats ignorados de Tab para que no activen otros widgets.
            if repeat
                && !matches!(
                    key,
                    Key::ArrowDown | Key::ArrowUp | Key::PageDown | Key::PageUp | Key::Backspace
                )
            {
                continue;
            }
            if input.editing || ui.memory(|m| m.focused()) == Some(command_line_id()) {
                // Tab desde la terminal vuelve al primer pane (ciclo de 3).
                if key == Key::Tab && self.terminal_active {
                    self.switch_panel();
                    ui.memory_mut(|m| m.surrender_focus(terminal_id()));
                    continue;
                }
                // Con una caja de ruta enfocada, Enter/Escape los maneja el
                // propio pane al dibujarse; aquí solo actúa la línea de comandos.
                if ui.memory(|m| m.focused()) == Some(command_line_id()) {
                    match key {
                        Key::Escape => ui.memory_mut(|m| m.surrender_focus(command_line_id())),
                        Key::Enter => self.submit_command_line(ui),
                        _ => {}
                    }
                }
                continue;
            }
            // Procesar cada evento en orden: una ráfaga ↓, Tab, ↓ no se agrega
            // ni se aplica entera al panel que resulte activo al final del frame.
            match key {
                Key::Escape if modifiers.shift => self.minimize_to_tray(ui),
                Key::Escape if !self.state.active_panel().filter.is_empty() => {
                    self.state.active_panel_mut().set_filter(String::new())
                }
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
                    if !p.filter.is_empty() && !modifiers.ctrl {
                        let mut filter = p.filter.clone();
                        filter.pop();
                        p.set_filter(filter);
                        continue;
                    }
                    if repeat {
                        continue;
                    }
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
                    self.mask_focus = 0;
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
                Key::F8 | Key::Delete => self.prepare(self.delete_kind(modifiers.shift)),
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
        let focus = self.prompt_focus;
        let mut text_clicked = false;
        egui::Window::new(title)
            .collapsible(false)
            .resizable(false)
            .show(ui.ctx(), |ui| {
                if focus == 0 {
                    ui.memory_mut(|m| m.request_focus(prompt_text_id()));
                }
                ui.label(label);
                let response = ui.add_sized(
                    [220.0, 20.0],
                    egui::TextEdit::singleline(&mut prompt.text).id(prompt_text_id()),
                );
                if let Some(error) = &prompt.error {
                    ui.colored_label(egui::Color32::RED, error);
                }
                text_clicked = response.clicked();
                let enter = response.lost_focus() && ui.input(|i| i.key_pressed(Key::Enter));
                cancel = ui.input(|i| i.key_pressed(Key::Escape));
                ui.horizontal(|ui| {
                    let accept_resp = ui.button("Aceptar");
                    let cancel_resp = ui.button("Cancelar");
                    if focus == 1 {
                        accept_resp.request_focus();
                    }
                    if focus == 2 {
                        cancel_resp.request_focus();
                    }
                    accept = accept_resp.clicked() || enter;
                    cancel |= cancel_resp.clicked();
                });
            });
        if text_clicked {
            self.prompt_focus = 0;
        }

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

            let focus_accept = self.confirm_focus_accept;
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
                        let accept_resp = ui.button("Aceptar");
                        let cancel_resp = ui.button("Cancelar");
                        if focus_accept {
                            accept_resp.request_focus();
                        } else {
                            cancel_resp.request_focus();
                        }
                        accept = accept_resp.clicked();
                        cancel = cancel_resp.clicked() || ui.input(|i| i.key_pressed(Key::Escape));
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
                    let cancel_resp = ui.button("Cancelar");
                    cancel_resp.request_focus();
                    cancel = cancel_resp.clicked() || ui.input(|i| i.key_pressed(Key::Escape));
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
    /// Abre el asistente SSH para el panel de archivos activo (RC-025).
    fn open_connect(&mut self) {
        self.terminal_active = false;
        self.connect.open(self.state.active);
    }

    /// Cierra el pane de terminal y libera su shell (RC-016/RC-023).
    fn close_terminal(&mut self, ui: &egui::Ui) {
        self.terminal_open = false;
        self.terminal_active = false;
        self.terminal_reveal = false;
        self.term = None;
        self.term_error = None;
        ui.memory_mut(|m| m.surrender_focus(terminal_id()));
    }

    /// Pane de terminal a la derecha del derecho: shell real sobre PTY.
    /// Devuelve `true` si el clic cayó dentro del pane.
    fn draw_terminal(&mut self, ui: &mut egui::Ui) -> bool {
        let p = theme::palette(ui);
        let active = self.terminal_active;
        let width = ui.available_width();
        let height = ui.available_height();
        let mut clicked = false;
        let mut close_requested = false;
        egui::Frame::new()
            .fill(p.surface)
            .stroke(egui::Stroke::new(
                if active { 2.0 } else { 1.0 },
                if active { p.accent } else { p.border },
            ))
            .corner_radius(10)
            .inner_margin(egui::Margin {
                left: 10,
                right: 10,
                top: 6,
                bottom: 10,
            })
            .show(ui, |ui| {
                let layer = ui.layer_id();
                ui.memory_mut(|m| m.interested_in_focus(terminal_id(), layer));
                // RC-023: activa, la terminal retiene el foco egui y todo el
                // teclado salvo cuando se edita un texto (comandos, ruta o
                // diálogo), que conserva su propio ámbito.
                let editing_text = matches!(ui.memory(|m| m.focused()), Some(id)
                    if id == command_line_id()
                        || id == panel::path_input_id(PanelSide::Left)
                        || id == panel::path_input_id(PanelSide::Right)
                        || id == prompt_text_id()
                        || id == mask_text_id());
                if self.terminal_active && !editing_text {
                    ui.memory_mut(|m| m.request_focus(terminal_id()));
                }
                ui.set_width((width - 20.0).max(0.0));
                ui.set_min_height((height - 20.0).max(0.0));
                ui.horizontal(|ui| {
                    ui.set_height(28.0);
                    ui.label(
                        egui::RichText::new("Terminal")
                            .size(16.0)
                            .family(egui::FontFamily::Name("rc-bold".into())),
                    );
                    ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                        // RC-023: cerrar en la esquina superior derecha,
                        // pegado al distintivo ACTIVO.
                        let close_resp = theme::tool(ui, Icon::Close, "Cerrar terminal", true);
                        if close_resp.clicked() {
                            close_requested = true;
                        }
                        #[cfg(test)]
                        ui.data_mut(|data| {
                            data.insert_temp(
                                egui::Id::unique("test-terminal-close-rect"),
                                close_resp.rect,
                            )
                        });
                        if active {
                            egui::Frame::new()
                                .fill(p.badge)
                                .stroke(egui::Stroke::new(1.0, p.accent))
                                .corner_radius(4)
                                .inner_margin(egui::Margin::symmetric(7, 2))
                                .show(ui, |ui| {
                                    ui.label(
                                        egui::RichText::new("ACTIVO")
                                            .size(11.0)
                                            .color(p.badge_text),
                                    );
                                });
                        } else {
                            ui.label(egui::RichText::new("Shell").color(p.muted));
                        }
                    });
                });
                ui.add_space(5.0);
                let Some(term) = self.term.as_mut() else {
                    let msg = self.term_error.as_deref().unwrap_or("Iniciando…");
                    ui.colored_label(Color32::LIGHT_RED, msg);
                    return;
                };
                term.poll();
                let (rect, response) = ui.allocate_exact_size(
                    egui::vec2(ui.available_width(), ui.available_height()),
                    egui::Sense::click(),
                );
                if response.clicked() {
                    clicked = true;
                    ui.memory_mut(|m| m.request_focus(terminal_id()));
                }
                #[cfg(test)]
                ui.data_mut(|data| data.insert_temp(egui::Id::unique("test-terminal-rect"), rect));
                let font = egui::FontId::monospace(crate::terminal::TERMINAL_FONT_SIZE);
                let cell = ui
                    .painter()
                    .layout_no_wrap("M".into(), font.clone(), p.text)
                    .size();
                let (cell_w, line_h) = (cell.x.max(1.0), cell.y.max(1.0));
                let cols = ((rect.width() / cell_w) as usize).max(1);
                let rows = ((rect.height() / line_h) as usize).max(1);
                term.resize(cols, rows);
                if response.hovered() {
                    let dy = ui.input(|i| i.smooth_scroll_delta.y);
                    if dy != 0.0 {
                        term.scroll_view((dy / line_h).round() as i32);
                    }
                }
                let focused = self.terminal_active
                    && self.pending.is_none()
                    && self.prompt.is_none()
                    && self.mask.is_none()
                    && !self.favorites.is_open()
                    && !self.connect.is_open()
                    && self.job.is_none()
                    && !egui::Popup::is_any_open(ui.ctx())
                    && !editing_text;
                if focused {
                    let events = ui.input(|i| i.events.clone());
                    for event in events {
                        match event {
                            egui::Event::Text(text) => term.write_input(text.as_bytes()),
                            egui::Event::Paste(text) => term.write_input(text.as_bytes()),
                            egui::Event::Key {
                                key,
                                pressed: true,
                                modifiers,
                                ..
                            } => {
                                if let Some(bytes) = term.key_bytes(key, &modifiers) {
                                    term.write_input(&bytes);
                                }
                            }
                            _ => {}
                        }
                    }
                    term.poll();
                }
                if !term.is_exited() {
                    ui.ctx()
                        .request_repaint_after(std::time::Duration::from_millis(50));
                }
                let view = term.view(rows);
                let painter = ui.painter().with_clip_rect(rect);
                for (row, line) in view.lines.iter().enumerate() {
                    let y = rect.top() + row as f32 * line_h;
                    let mut x = rect.left();
                    let mut run_text = String::new();
                    let mut run_style: Option<(Color32, Option<Color32>, bool)> = None;
                    let flush =
                        |painter: &egui::Painter,
                         x: &mut f32,
                         text: &mut String,
                         style: Option<(Color32, Option<Color32>, bool)>| {
                            let Some((fg, bg, underline)) = style else {
                                return;
                            };
                            if text.is_empty() {
                                return;
                            }
                            let width = text.chars().count() as f32 * cell_w;
                            if let Some(bg) = bg {
                                painter.rect_filled(
                                    egui::Rect::from_min_size(
                                        egui::pos2(*x, y),
                                        egui::vec2(width, line_h),
                                    ),
                                    0.0,
                                    bg,
                                );
                            }
                            let galley =
                                painter.layout_no_wrap(std::mem::take(text), font.clone(), fg);
                            painter.galley(egui::pos2(*x, y), galley, fg);
                            if underline {
                                painter.line_segment(
                                    [
                                        egui::pos2(*x, y + line_h - 2.0),
                                        egui::pos2(*x + width, y + line_h - 2.0),
                                    ],
                                    egui::Stroke::new(1.0, fg),
                                );
                            }
                            *x += width;
                        };
                    for (col, cell) in line.iter().enumerate() {
                        let cursor_here = view.cursor == Some((row, col));
                        let mut fg = cell.style.fg.unwrap_or(p.text);
                        let mut bg = cell.style.bg;
                        if cell.style.dim {
                            let base = bg.unwrap_or(p.surface);
                            fg = Color32::from_rgb(
                                ((fg.r() as u16 * 55 + base.r() as u16 * 45) / 100) as u8,
                                ((fg.g() as u16 * 55 + base.g() as u16 * 45) / 100) as u8,
                                ((fg.b() as u16 * 55 + base.b() as u16 * 45) / 100) as u8,
                            );
                        }
                        if cell.style.reverse != cursor_here {
                            let other = bg.unwrap_or(p.surface);
                            bg = Some(fg);
                            fg = other;
                        }
                        let style = (fg, bg, cell.style.underline);
                        if run_style == Some(style) {
                            run_text.push(cell.ch);
                        } else {
                            flush(&painter, &mut x, &mut run_text, run_style);
                            run_style = Some(style);
                            run_text.push(cell.ch);
                        }
                    }
                    flush(&painter, &mut x, &mut run_text, run_style);
                }
            });
        if close_requested {
            self.close_terminal(ui);
        }
        clicked
    }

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

        if self.terminal_open && self.term.is_none() && self.term_error.is_none() {
            let cwd = self.state.active_panel().path.clone();
            match crate::terminal::TermState::spawn(&cwd, 80, 24) {
                Ok(term) => self.term = Some(term),
                Err(error) => self.term_error = Some(error),
            }
        }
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
                if self.terminal_open {
                    let viewport_w = ui.available_width();
                    let viewport_h = ui.available_height();
                    let pane_w = ((viewport_w - 14.0) / 2.0).max(280.0);
                    let viewport_h = (viewport_h - 18.0).max(1.0);
                    let reveal = self.terminal_reveal;
                    let target = if self.terminal_active {
                        2
                    } else if self.state.active == PanelSide::Right {
                        1
                    } else {
                        0
                    };
                    let mut area = egui::ScrollArea::horizontal()
                        .id_salt("panes-row")
                        .max_height(viewport_h)
                        .scroll_bar_visibility(
                            egui::scroll_area::ScrollBarVisibility::AlwaysVisible,
                        );
                    if reveal {
                        area = area.horizontal_scroll_offset(if target == 2 {
                            (pane_w * 3.0 + 28.0 - viewport_w).max(0.0)
                        } else {
                            0.0
                        });
                    }
                    area.show(ui, |ui| {
                        ui.set_min_size(egui::vec2(pane_w * 3.0 + 28.0, viewport_h));
                        let origin = ui.min_rect().min;
                        let pane_rect = |i: usize| {
                            egui::Rect::from_min_size(
                                egui::pos2(origin.x + i as f32 * (pane_w + 14.0), origin.y),
                                egui::vec2(pane_w, viewport_h),
                            )
                        };
                        let mut left_ui =
                            ui.new_child(egui::UiBuilder::new().max_rect(pane_rect(0)));
                        let left = panel::draw(
                            &mut left_ui,
                            &mut self.state.left,
                            PanelSide::Left,
                            self.state.active == PanelSide::Left && !self.terminal_active,
                            &self.favorites.entries,
                        );
                        let mut right_ui =
                            ui.new_child(egui::UiBuilder::new().max_rect(pane_rect(1)));
                        let right = panel::draw(
                            &mut right_ui,
                            &mut self.state.right,
                            PanelSide::Right,
                            self.state.active == PanelSide::Right && !self.terminal_active,
                            &self.favorites.entries,
                        );
                        let mut term_ui =
                            ui.new_child(egui::UiBuilder::new().max_rect(pane_rect(2)));
                        let term_clicked = self.draw_terminal(&mut term_ui);
                        let out = (left, right, term_clicked);
                        self.terminal_reveal = false;
                        out
                    })
                    .inner
                } else {
                    ui.columns(2, |columns| {
                        let left = panel::draw(
                            &mut columns[0],
                            &mut self.state.left,
                            PanelSide::Left,
                            self.state.active == PanelSide::Left,
                            &self.favorites.entries,
                        );
                        let right = panel::draw(
                            &mut columns[1],
                            &mut self.state.right,
                            PanelSide::Right,
                            self.state.active == PanelSide::Right,
                            &self.favorites.entries,
                        );
                        (left, right, false)
                    })
                }
            })
            .inner;
        self.visible_rows = [clicked.0.visible_rows, clicked.1.visible_rows];
        // El clic de selección activa el panel correspondiente para los atajos.
        if clicked.0.row_clicked {
            self.state.active = PanelSide::Left;
        } else if clicked.1.row_clicked {
            self.state.active = PanelSide::Right;
        }
        if clicked.0.row_clicked || clicked.1.row_clicked {
            self.terminal_active = false;
            ui.memory_mut(|m| m.surrender_focus(terminal_id()));
        }
        if clicked.2 {
            self.terminal_active = true;
        }
        // Clic en una caja de ruta o en la línea de comandos: la terminal cede.
        let focused = ui.memory(|m| m.focused());
        if focused == Some(panel::path_input_id(PanelSide::Left)) {
            self.state.active = PanelSide::Left;
        }
        if focused == Some(panel::path_input_id(PanelSide::Right)) {
            self.state.active = PanelSide::Right;
        }
        // Solo un texto en edición (ruta o línea de comandos) cede la
        // terminal; cualquier otro foco conserva el tipeo exclusivo (RC-023).
        let editing_text = matches!(focused, Some(id)
            if id == command_line_id()
                || id == panel::path_input_id(PanelSide::Left)
                || id == panel::path_input_id(PanelSide::Right));
        if self.terminal_active && editing_text {
            self.terminal_active = false;
        }
        for (side, action) in [
            (PanelSide::Left, clicked.0.favorite_action),
            (PanelSide::Right, clicked.1.favorite_action),
        ] {
            if let Some(action) = action
                && self.pending.is_none()
                && self.prompt.is_none()
                && self.mask.is_none()
                && self.job.is_none()
            {
                self.state.active = side;
                self.terminal_active = false;
                ui.memory_mut(|m| {
                    m.surrender_focus(terminal_id());
                    m.surrender_focus(command_line_id());
                    m.surrender_focus(panel::path_input_id(PanelSide::Left));
                    m.surrender_focus(panel::path_input_id(PanelSide::Right));
                });
                let panel = self.state.active_panel_mut();
                panel.path_draft = None;
                if let Some(status) = self.favorites.handle(action, panel) {
                    self.state.status = status;
                }
                ui.ctx().request_repaint();
            }
        }
        if let Some(path) = clicked.0.opened_file.or(clicked.1.opened_file) {
            self.open_external(path);
        }

        let before_shortcuts = (
            self.state.left.path.clone(),
            self.state.left.selected,
            self.state.left.filter.clone(),
            self.state.right.path.clone(),
            self.state.right.selected,
            self.state.right.filter.clone(),
        );
        self.shortcuts(ui, shortcuts);
        if before_shortcuts
            != (
                self.state.left.path.clone(),
                self.state.left.selected,
                self.state.left.filter.clone(),
                self.state.right.path.clone(),
                self.state.right.selected,
                self.state.right.filter.clone(),
            )
        {
            // Los paneles ya se dibujaron: revelar el nuevo cursor en el siguiente frame.
            ui.ctx().request_repaint();
        }
        if let Some(status) = self.favorites.show(ui) {
            self.state.status = status;
        }
        if let Some((side, connected)) = self.connect.show(ui) {
            if let Some(mount) = connected.sshfs_mount {
                self.ssh_mounts.push(mount);
            }
            let path = connected.path;
            match side {
                PanelSide::Left => self.state.left.navigate(path.clone()),
                PanelSide::Right => self.state.right.navigate(path.clone()),
            }
            self.state.active = side;
            self.terminal_active = false;
            self.state.status = format!("Conectado por SSH: {}", path.display());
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
    fn returning_to_parent_reveals_previous_folder_in_each_panel() {
        let base = std::env::temp_dir().join(format!(
            "rc-parent-ui-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        for i in 0..60 {
            std::fs::create_dir_all(base.join(format!("folder-{i:02}"))).unwrap();
        }
        let ctx = egui::Context::default();
        let mut app = CommanderApp::new(AppState::new(base.clone(), base.clone()));
        ready(&ctx, &mut app);
        for (side, row, use_parent_entry) in
            [(PanelSide::Left, 40, true), (PanelSide::Right, 50, false)]
        {
            assert_eq!(app.state.active, side);
            app.state.active_panel_mut().selected = Some(row);
            ready(&ctx, &mut app);
            let child = app
                .state
                .active_panel()
                .selected_entry()
                .unwrap()
                .path
                .clone();
            let inactive_before = match side {
                PanelSide::Left => app.state.right.selected,
                PanelSide::Right => app.state.left.selected,
            };
            key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
            assert_eq!(app.state.active_panel().path, child);
            assert_eq!(app.state.active_panel().selected, Some(0));
            ready(&ctx, &mut app);
            if use_parent_entry {
                key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
            } else {
                key(&ctx, &mut app, Key::Backspace, Modifiers::NONE);
            }
            ready(&ctx, &mut app);
            assert_eq!(app.state.active_panel().selected, Some(row));
            assert_eq!(
                app.state.active_panel().selected_entry().unwrap().path,
                child
            );
            let rect = ctx
                .data(|d| d.get_temp::<egui::Rect>(panel::row_test_id(side, row)))
                .unwrap();
            // Lejos del inicio: la fila debe volver al viewport del panel.
            assert!(rect.top() >= 110.0 && rect.bottom() <= 650.0, "{rect:?}");
            assert_eq!(
                match side {
                    PanelSide::Left => app.state.right.selected,
                    PanelSide::Right => app.state.left.selected,
                },
                inactive_before
            );
            key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        }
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
    fn favorites_menu_saves_reloads_opens_edits_and_removes_from_either_panel() {
        let base = std::env::temp_dir().join(format!(
            "rc-favorites-ui-{}-{}",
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
        let file = base.join("favorites.tsv");
        let ctx = egui::Context::default();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        app.favorites = FavoritesUi::new(Some(file.clone()));
        let click_named = |ctx: &egui::Context, app: &mut CommanderApp, name: &str| {
            ready(ctx, app);
            let pos = ctx
                .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique(name)))
                .unwrap_or_else(|| panic!("missing widget {name}"))
                .center();
            click(ctx, app, pos);
            ready(ctx, app);
        };
        click_named(&ctx, &mut app, "favorites-button-Left");
        click_named(&ctx, &mut app, "favorites-save-menu");
        assert!(app.favorites.is_open());
        // Form typing must not feed the quick filter or keyboard commands.
        frame(&ctx, &mut app, vec![egui::Event::Text("Proyectos".into())]);
        assert!(app.state.left.filter.is_empty());
        click_named(&ctx, &mut app, "favorite-note");
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Text("Nota de prueba".into())],
        );
        click_named(&ctx, &mut app, "favorite-save");
        assert!(!app.favorites.is_open(), "status: {}", app.state.status);
        assert_eq!(app.favorites.entries.len(), 1);
        assert_eq!(app.favorites.entries[0].path, left);
        assert_eq!(app.favorites.entries[0].name, "Proyectos");
        assert_eq!(app.favorites.entries[0].note, "Nota de prueba");
        assert_eq!(
            rc_core::favorites::load(&file).unwrap(),
            app.favorites.entries
        );

        app.favorites = FavoritesUi::new(Some(file.clone()));
        click_named(&ctx, &mut app, "favorites-button-Right");
        click_named(&ctx, &mut app, "favorites-open-0");
        assert_eq!(app.state.active, PanelSide::Right);
        assert_eq!(app.state.right.path, left);
        assert_eq!(app.state.left.path, left);

        click_named(&ctx, &mut app, "favorites-button-Right");
        click_named(&ctx, &mut app, "favorites-manage-menu");
        assert!(app.favorites.is_open());
        click_named(&ctx, &mut app, "favorite-edit-0");
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Text("Nuevo nombre".into())],
        );
        click_named(&ctx, &mut app, "favorite-save");
        assert_eq!(app.favorites.entries[0].name, "Nuevo nombre");
        assert!(app.favorites.is_open());
        click_named(&ctx, &mut app, "favorite-remove-0");
        assert!(app.favorites.entries.is_empty());
        assert!(rc_core::favorites::load(&file).unwrap().is_empty());
        assert!(left.is_dir() && right.is_dir());
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert!(!app.favorites.is_open());
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn options_checkbox_toggles_hidden_entries_in_both_panels() {
        let base = std::env::temp_dir().join(format!(
            "rc-hidden-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        let left = base.join("left");
        let right = base.join("right");
        for dir in [&left, &right] {
            std::fs::create_dir_all(dir.join(".hidden-dir")).unwrap();
            std::fs::create_dir_all(dir.join("sub")).unwrap();
            std::fs::write(dir.join(".note"), "hidden").unwrap();
            std::fs::write(dir.join("note"), "visible").unwrap();
            std::fs::write(dir.join("sub/.note"), "hidden").unwrap();
        }
        let ctx = egui::Context::default();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        assert!(
            app.state
                .left
                .entries
                .iter()
                .any(|e| e.name == ".hidden-dir")
        );
        app.state.left.set_filter("note".into());
        app.state.left.select_all();
        ready(&ctx, &mut app);
        let menu_pos = ctx
            .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-options-menu")))
            .unwrap()
            .center();
        click(&ctx, &mut app, menu_pos);
        ready(&ctx, &mut app);
        let checkbox_pos = ctx
            .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-show-hidden")))
            .unwrap()
            .center();
        click(&ctx, &mut app, checkbox_pos);
        assert!(app.state.left.hide_hidden && app.state.right.hide_hidden);
        assert_eq!(app.state.left.filter, "note");
        assert_eq!(app.state.left.entries.len(), 1);
        assert_eq!(app.state.left.operation_sources(), vec![left.join("note")]);
        assert!(app.state.right.entries.iter().any(|e| e.name == ".."));
        assert!(
            !app.state
                .right
                .entries
                .iter()
                .any(|e| e.name == ".hidden-dir" || e.name == ".note")
        );
        app.state.right.navigate(right.join("sub"));
        assert_eq!(app.state.right.entries.len(), 1);
        app.state.right.refresh();
        assert_eq!(app.state.right.entries.len(), 1);
        if !egui::Popup::is_any_open(&ctx) {
            click(&ctx, &mut app, menu_pos);
        }
        ready(&ctx, &mut app);
        let checkbox_pos = ctx
            .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-show-hidden")))
            .unwrap()
            .center();
        click(&ctx, &mut app, checkbox_pos);
        assert!(!app.state.left.hide_hidden && !app.state.right.hide_hidden);
        assert_eq!(app.state.left.entries.len(), 2);
        assert_eq!(app.state.left.operation_sources(), vec![left.join("note")]);
        assert!(app.state.right.entries.iter().any(|e| e.name == ".note"));
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn quick_filter_keeps_navigation_and_operations_on_visible_entries() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        frame(
            &ctx,
            &mut app,
            vec![
                egui::Event::Text("FILE".into()),
                egui::Event::Text("09".into()),
            ],
        );
        // These characters are not contiguous in the fixture names.
        assert!(app.state.left.entries.is_empty());
        assert!(app.state.left.operation_sources().is_empty());
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        frame(&ctx, &mut app, vec![egui::Event::Text("09".into())]);
        assert_eq!(app.state.left.entries.len(), 11);
        assert_eq!(app.state.right.filter, "");
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        let path = app.state.left.selected_entry().unwrap().path.clone();
        key(&ctx, &mut app, Key::Insert, Modifiers::NONE);
        assert_eq!(app.state.left.operation_sources(), vec![path.clone()]);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        frame(&ctx, &mut app, vec![egui::Event::Text("9999".into())]);
        assert!(app.state.right.entries.is_empty());
        assert_eq!(app.state.left.filter, "09");
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        key(&ctx, &mut app, Key::Backspace, Modifiers::NONE);
        key(&ctx, &mut app, Key::Backspace, Modifiers::NONE);
        assert!(app.state.left.filter.is_empty());
        assert_eq!(app.state.left.operation_sources(), vec![path]);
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

    #[test]
    fn panels_start_with_cursor_on_first_row() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("firstrow");
        std::fs::write(left.join("a.txt"), "a").unwrap();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        ready(&ctx, &mut app);
        assert_eq!(app.state.left.selected, Some(0));
        assert_eq!(app.state.right.selected, Some(0));
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn path_box_navigates_on_enter_rejects_invalid_and_escape_cancels() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("pathbox");
        let other = base.join("other");
        std::fs::create_dir_all(&other).unwrap();
        std::fs::write(other.join("inner.txt"), "x").unwrap();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        ready(&ctx, &mut app);
        let click_path = |ctx: &egui::Context, app: &mut CommanderApp| {
            let rect = ctx
                .data(|d| d.get_temp::<egui::Rect>(panel::path_test_id(PanelSide::Left)))
                .unwrap();
            click(ctx, app, egui::pos2(rect.left() + 14.0, rect.center().y));
        };
        click_path(&ctx, &mut app);
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Text(other.to_string_lossy().into_owned())],
        );
        // Editando la ruta, las flechas no navegan los paneles.
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        assert_eq!(app.state.left.selected, Some(0));
        key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
        assert_eq!(app.state.left.path, other);
        assert_eq!(app.state.left.selected, Some(0));
        assert_eq!(app.state.left.path_draft, None);
        assert_eq!(app.state.right.path, right);

        // Ruta inválida: no navega y deja error visible en el panel.
        click_path(&ctx, &mut app);
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Text("/ruta-que-no-existe-rc016".into())],
        );
        key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
        assert_eq!(app.state.left.path, other);
        assert!(app.state.left.error.is_some());

        // Escape cancela la edición sin navegar.
        click_path(&ctx, &mut app);
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Text(right.to_string_lossy().into_owned())],
        );
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert_eq!(app.state.left.path, other);
        assert_eq!(app.state.left.path_draft, None);
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn rejected_network_uri_preserves_panel_and_does_not_echo_password() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("network-rejected");
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        ready(&ctx, &mut app);
        let rect = ctx
            .data(|d| d.get_temp::<egui::Rect>(panel::path_test_id(PanelSide::Right)))
            .unwrap();
        click(
            &ctx,
            &mut app,
            egui::pos2(rect.left() + 14.0, rect.center().y),
        );
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Text("sftp://user:secret@server/".into())],
        );
        key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
        assert_eq!(app.state.left.path, left);
        assert_eq!(app.state.right.path, right);
        assert!(!app.state.right.error.as_ref().unwrap().contains("secret"));
        assert!(app.state.right.path_draft.is_none());
        std::fs::remove_dir_all(base).unwrap();
    }

    #[cfg(target_os = "linux")]
    #[test]
    #[ignore = "Requiere recurso autorizado ya montado en GVFS; solo lectura"]
    fn path_box_opens_live_mounted_network_uri() {
        let uri =
            std::env::var("RUSTCOMMANDER_TEST_NETWORK_URI").expect("URI de recurso ya montado");
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("network-live");
        let mut app = CommanderApp::new(AppState::new(left.clone(), right.clone()));
        ready(&ctx, &mut app);
        let rect = ctx
            .data(|d| d.get_temp::<egui::Rect>(panel::path_test_id(PanelSide::Right)))
            .unwrap();
        click(
            &ctx,
            &mut app,
            egui::pos2(rect.left() + 14.0, rect.center().y),
        );
        frame(&ctx, &mut app, vec![egui::Event::Text(uri)]);
        key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
        assert!(
            app.state.right.error.is_none(),
            "{:?}",
            app.state.right.error
        );
        assert_eq!(app.state.left.path, left);
        assert_ne!(app.state.right.path, right);
        assert!(app.state.right.path.is_absolute());
        if let Ok(name) = std::env::var("RUSTCOMMANDER_TEST_NETWORK_ENTRY") {
            assert!(
                app.state
                    .right
                    .entries
                    .iter()
                    .any(|entry| entry.name == name)
            );
        }
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn tab_cycles_left_right_terminal_left() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("terminal-cycle");
        let mut app = CommanderApp::new(AppState::new(left, right));
        app.terminal_open = true;
        ready(&ctx, &mut app);
        assert!(app.term.is_some());
        assert_eq!(app.state.active, PanelSide::Left);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.state.active, PanelSide::Right);
        assert!(!app.terminal_active);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert!(app.terminal_active);
        frame(&ctx, &mut app, vec![]);
        let rect = ctx
            .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-terminal-rect")))
            .unwrap();
        assert!(rect.right() <= 1120.0);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.state.active, PanelSide::Left);
        assert!(!app.terminal_active);
        frame(&ctx, &mut app, vec![]);
        let rect = ctx
            .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-terminal-rect")))
            .unwrap();
        assert!(rect.left() >= 1120.0);
        drop(app);
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn terminal_echo_roundtrip_through_pty() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("terminal");
        let mut app = CommanderApp::new(AppState::new(left.clone(), right));
        app.terminal_open = true;
        app.terminal_active = true;
        app.terminal_reveal = true;
        ready(&ctx, &mut app);
        assert!(app.term.is_some(), "spawn: {:?}", app.term_error);
        // Esperar a que el scroll horizontal revele el pane en pantalla.
        let mut rect = egui::Rect::EVERYTHING;
        for _ in 0..80 {
            frame(&ctx, &mut app, vec![]);
            rect = ctx
                .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-terminal-rect")))
                .expect("rect de terminal dibujado");
            if rect.right() <= 1120.0 && rect.left() >= 0.0 {
                break;
            }
        }
        assert!(
            rect.right() <= 1120.0,
            "el pane de terminal no quedó visible: {rect:?}"
        );
        click(&ctx, &mut app, rect.center());
        assert!(app.terminal_active);
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Text("printf 'rc016_%s_ok\\n' done".into())],
        );
        key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
        let mut found = false;
        for _ in 0..100 {
            std::thread::sleep(std::time::Duration::from_millis(10));
            frame(&ctx, &mut app, vec![]);
            if app
                .term
                .as_ref()
                .is_some_and(|t| t.all_text().contains("rc016_done_ok"))
            {
                found = true;
                break;
            }
        }
        assert!(found, "salida de la shell no llegó a la pantalla");
        assert_eq!(app.state.left.path, left);
        drop(app);
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn confirm_dialog_focuses_buttons_and_tab_cycles_between_them() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("confirm-tab");
        std::fs::write(left.join("a.txt"), b"datos").unwrap();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right));
        ready(&ctx, &mut app);
        app.state.left.selected = app
            .state
            .left
            .entries
            .iter()
            .position(|e| e.name == "a.txt");
        app.prepare(OperationKind::Delete);
        assert!(app.pending.is_some(), "status: {}", app.state.status);
        ready(&ctx, &mut app);
        assert!(app.confirm_focus_accept);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert!(!app.confirm_focus_accept);
        key(&ctx, &mut app, Key::Tab, Modifiers::SHIFT);
        assert!(app.confirm_focus_accept);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert!(!app.confirm_focus_accept);
        // Enter sobre Cancelar enfocado: no borra nada.
        key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
        assert!(app.pending.is_none());
        assert!(left.join("a.txt").exists());
        // Escape también cancela, y al reabrir el foco vuelve a Aceptar.
        app.prepare(OperationKind::Delete);
        assert!(app.pending.is_some(), "status: {}", app.state.status);
        ready(&ctx, &mut app);
        assert!(app.confirm_focus_accept);
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert!(app.pending.is_none());
        assert!(left.join("a.txt").exists());
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn prompt_tab_cycles_text_and_buttons_without_switching_panel() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        key(&ctx, &mut app, Key::F7, Modifiers::NONE);
        assert!(app.prompt.is_some());
        assert_eq!(app.prompt_focus, 0);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.prompt_focus, 1);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.prompt_focus, 2);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.prompt_focus, 0);
        assert_eq!(app.state.active, PanelSide::Left);
        // Enter sobre Cancelar enfocado cierra sin crear nada.
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
        assert!(app.prompt.is_none());
        assert_eq!(app.state.status, "Diálogo cancelado");
    }

    #[test]
    fn mask_tab_cycles_text_and_buttons() {
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        key(&ctx, &mut app, Key::Plus, Modifiers::NONE);
        assert!(app.mask.is_some());
        assert_eq!(app.mask_focus, 0);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.mask_focus, 1);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(app.mask_focus, 2);
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert!(app.mask.is_none());
    }

    #[test]
    fn terminal_typing_is_exclusive_and_altgr_characters_reach_the_shell() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("terminal-exclusive");
        let mut app = CommanderApp::new(AppState::new(left.clone(), right));
        app.terminal_open = true;
        app.terminal_active = true;
        app.terminal_reveal = true;
        ready(&ctx, &mut app);
        assert!(app.term.is_some(), "spawn: {:?}", app.term_error);
        let mut rect = egui::Rect::EVERYTHING;
        for _ in 0..80 {
            frame(&ctx, &mut app, vec![]);
            rect = ctx
                .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-terminal-rect")))
                .expect("rect de terminal dibujado");
            if rect.right() <= 1120.0 && rect.left() >= 0.0 {
                break;
            }
        }
        click(&ctx, &mut app, rect.center());
        assert!(app.terminal_active);
        let selected = app.state.left.selected;
        // `@` y `|` llegan como texto (AltGr): van a la shell sin disparar
        // el filtro rápido ni mover el cursor del panel.
        frame(
            &ctx,
            &mut app,
            vec![egui::Event::Text("printf '@|%s\\n' ok".into())],
        );
        key(&ctx, &mut app, Key::Enter, Modifiers::NONE);
        let mut found = false;
        for _ in 0..100 {
            std::thread::sleep(std::time::Duration::from_millis(10));
            frame(&ctx, &mut app, vec![]);
            if app
                .term
                .as_ref()
                .is_some_and(|t| t.all_text().contains("@|ok"))
            {
                found = true;
                break;
            }
        }
        assert!(found, "los caracteres AltGr no llegaron a la shell");
        assert_eq!(app.state.left.selected, selected);
        assert!(app.state.left.filter.is_empty());
        drop(app);
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn terminal_close_button_closes_the_pane() {
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("terminal-close");
        let mut app = CommanderApp::new(AppState::new(left.clone(), right));
        app.terminal_open = true;
        app.terminal_active = true;
        app.terminal_reveal = true;
        ready(&ctx, &mut app);
        assert!(app.term.is_some(), "spawn: {:?}", app.term_error);
        let mut close_rect = egui::Rect::EVERYTHING;
        for _ in 0..80 {
            frame(&ctx, &mut app, vec![]);
            close_rect = ctx
                .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-terminal-close-rect")))
                .expect("rect de cierre dibujado");
            let term_rect = ctx
                .data(|d| d.get_temp::<egui::Rect>(egui::Id::unique("test-terminal-rect")))
                .expect("rect de terminal dibujado");
            if close_rect.right() <= 1120.0 && term_rect.left() >= 0.0 {
                break;
            }
        }
        click(&ctx, &mut app, close_rect.center());
        assert!(!app.terminal_open);
        assert!(!app.terminal_active);
        assert!(app.term.is_none());
        drop(app);
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn delete_key_prepares_same_as_f8_and_ignores_parent_entry() {
        // RC-024: Supr equivale a F8 sobre seleccionados/marcados, pero
        // nunca sobre la entrada padre `..`.
        let ctx = egui::Context::default();
        let (base, left, right) = real_dirs("delete-key");
        std::fs::write(left.join("a.txt"), b"datos").unwrap();
        let mut app = CommanderApp::new(AppState::new(left.clone(), right));
        ready(&ctx, &mut app);
        assert_eq!(
            app.state.left.selected_entry().map(|e| e.name.as_str()),
            Some("..")
        );
        key(&ctx, &mut app, Key::Delete, Modifiers::NONE);
        assert!(
            app.pending.is_none(),
            "Supr sobre `..` no debe preparar nada: {}",
            app.state.status
        );
        app.state.left.selected = app
            .state
            .left
            .entries
            .iter()
            .position(|e| e.name == "a.txt");
        key(&ctx, &mut app, Key::Delete, Modifiers::NONE);
        let expected = app.delete_kind(false);
        assert_eq!(
            app.pending.as_ref().map(|p| p.operation.kind),
            Some(expected)
        );
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert!(app.pending.is_none());
        assert!(left.join("a.txt").exists());
        // F8 sigue preparando la misma operación.
        key(&ctx, &mut app, Key::F8, Modifiers::NONE);
        assert_eq!(
            app.pending.as_ref().map(|p| p.operation.kind),
            Some(expected)
        );
        key(&ctx, &mut app, Key::Escape, Modifiers::NONE);
        assert!(app.pending.is_none());
        assert!(left.join("a.txt").exists());
        std::fs::remove_dir_all(base).unwrap();
    }

    #[test]
    fn ssh_wizard_open_does_not_route_keys_to_panels() {
        // RC-025: con el asistente abierto, las teclas no navegan paneles.
        let ctx = egui::Context::default();
        let mut app = fixture();
        ready(&ctx, &mut app);
        app.open_connect();
        assert!(app.connect.is_open());
        key(&ctx, &mut app, Key::ArrowDown, Modifiers::NONE);
        key(&ctx, &mut app, Key::Tab, Modifiers::NONE);
        assert_eq!(
            (app.state.left.selected, app.state.right.selected),
            (Some(0), Some(0))
        );
        assert_eq!(app.state.active, PanelSide::Left);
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
        assert_eq!(app.state.left.selected, Some(0));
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
