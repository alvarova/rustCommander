//! Aplicación eframe: menú, dos paneles, línea de comandos, estado y
//! confirmación de operaciones de archivo.

use crate::panel;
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

/// Detecta una pulsación discreta (sin repetición de tecla mantenida) y consume
/// el evento para que egui no lo reenvíe ni lo vuelva a procesar en otro passe.
fn press_once(ui: &mut egui::Ui, modifiers: Modifiers, key: Key) -> bool {
    let pressed = ui.input(|input| {
        input.events.iter().any(|event| {
            matches!(
                event,
                egui::Event::Key {
                    key: k,
                    pressed: true,
                    repeat: false,
                    modifiers: m,
                    ..
                } if *k == key && m.matches_logically(modifiers)
            )
        })
    });
    if pressed {
        ui.input_mut(|input| input.consume_key(modifiers, key));
    }
    pressed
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
}

impl CommanderApp {
    pub fn new(state: AppState) -> Self {
        Self {
            state,
            pending: None,
            prompt: None,
            job: None,
            job_title: String::new(),
        }
    }

    fn menu_bar(&mut self, ui: &mut egui::Ui) {
        ui.horizontal(|ui| {
            ui.menu_button("Archivo", |ui| {
                if ui.button("Crear carpeta (F7)").clicked() {
                    self.start_create_dir();
                    ui.close();
                }
                if ui.button("Renombrar (F2)").clicked() {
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
                    self.prepare(OperationKind::Delete);
                    ui.close();
                }
                ui.separator();
                if ui.button("Salir").clicked() {
                    self.state.quit = true;
                    ui.ctx().send_viewport_cmd(egui::ViewportCommand::Close);
                }
            });
            ui.menu_button("Editar", |ui| {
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
            ui.menu_button("Ayuda", |ui| {
                if ui.button("Atajos y comandos").clicked() {
                    self.state.status = String::from(
                        "Tab cambia panel · ↑/↓ navega · Insert/Espacio marca · F7 carpeta · F2 renombrar",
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

    fn prepare(&mut self, kind: OperationKind) {
        let Some(operation) = self.state.prepare_operation(kind) else {
            self.state.status = String::from("Selecciona un elemento primero");
            return;
        };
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

    fn shortcuts(&mut self, ui: &mut egui::Ui) {
        if self.pending.is_some() || self.prompt.is_some() || self.job.is_some() {
            // Mientras hay un diálogo o una operación en curso no se procesan atajos.
            return;
        }
        let editing = ui.memory(|m| m.focused()) == Some(command_line_id());
        let escape = press_once(ui, Modifiers::NONE, Key::Escape);
        let enter = press_once(ui, Modifiers::NONE, Key::Enter);

        // Al escribir en la línea de comandos, solo Intro/Escape actúan:
        // ninguna tecla de navegación u operación se dispara por accidente.
        if editing {
            if escape {
                ui.memory_mut(|m| m.surrender_focus(command_line_id()));
            }
            if enter {
                self.submit_command_line(ui);
            }
            return;
        }

        let refresh = press_once(ui, Modifiers::CTRL, Key::R);
        let select_all = press_once(ui, Modifiers::CTRL, Key::A);
        // Combinaciones con modificador antes que las simples: `consume_key`
        // ignora Shift/Alt extra al comparar.
        let rename =
            press_once(ui, Modifiers::SHIFT, Key::F6) || press_once(ui, Modifiers::NONE, Key::F2);
        let switch = press_once(ui, Modifiers::NONE, Key::Tab);
        let copy = press_once(ui, Modifiers::NONE, Key::F5);
        let move_key = press_once(ui, Modifiers::NONE, Key::F6);
        let delete = press_once(ui, Modifiers::NONE, Key::F8);
        let create_dir = press_once(ui, Modifiers::NONE, Key::F7);
        let toggle_mark = press_once(ui, Modifiers::NONE, Key::Insert)
            || press_once(ui, Modifiers::NONE, Key::Space);
        let mut step = 0i32;
        ui.input(|input| {
            // Las flechas sí admiten repetición para recorrer listas largas.
            if input.key_pressed(Key::ArrowDown) {
                step += 1;
            }
            if input.key_pressed(Key::ArrowUp) {
                step -= 1;
            }
        });

        if escape {
            self.deselect_all();
        }
        if refresh {
            self.state.refresh_active();
            self.state.status = String::from("Panel actualizado");
        }
        if switch {
            self.switch_panel();
        }
        // Las flechas de este frame actúan sobre el panel activo tras el Tab.
        if step != 0 {
            self.state.move_selection(step);
        }
        if toggle_mark {
            self.state.active_panel_mut().toggle_mark();
        }
        if select_all {
            self.select_all();
        }
        if create_dir {
            self.start_create_dir();
        }
        if rename {
            self.start_rename();
        }
        if copy {
            self.prepare(OperationKind::Copy);
        }
        if move_key {
            self.prepare(OperationKind::Move);
        }
        if delete {
            self.prepare(OperationKind::Delete);
        }
        if enter {
            if self.state.command_line.trim().is_empty() {
                if let Some(path) = self.state.activate_selected() {
                    self.open_external(path);
                }
            } else {
                self.submit_command_line(ui);
            }
        }
    }

    /// Diálogo para crear carpeta (F7) o renombrar (F2 / Shift+F6).
    fn prompt_dialog(&mut self, ui: &mut egui::Ui) {
        let Some(prompt) = self.prompt.as_mut() else {
            return;
        };
        let title = match prompt.kind {
            PromptKind::CreateDir => "Crear carpeta (F7)",
            PromptKind::Rename(_) => "Renombrar (F2)",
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

impl eframe::App for CommanderApp {
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        egui::Panel::top("menu").show(ui, |ui| self.menu_bar(ui));
        egui::Panel::bottom("status").show(ui, |ui| {
            ui.horizontal(|ui| {
                ui.label("Línea de comandos:");
                ui.add_sized(
                    [ui.available_width(), 20.0],
                    egui::TextEdit::singleline(&mut self.state.command_line).id(command_line_id()),
                );
            });
            ui.separator();
            ui.label(&self.state.status);
            ui.label(format!(
                "{} elementos · Total Commander {}",
                self.state.active_panel().entries.len(),
                rc_core::REFERENCE_VERSION
            ));
        });

        let clicked = egui::CentralPanel::default()
            .show(ui, |ui| {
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
        self.shortcuts(ui);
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
        self.prompt_dialog(ui);
        self.confirm_dialog(ui);
        self.poll_job(ui);
    }
}
