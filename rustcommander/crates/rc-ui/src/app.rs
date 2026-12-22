//! Aplicación eframe: menú, dos paneles, línea de comandos, estado y
//! confirmación de operaciones de archivo.

use crate::panel;
use eframe::egui::{self, Key};
use rc_core::jobs::{self, JobHandle, JobStatus};
use rc_core::{AppState, Operation, OperationKind, PanelSide, PlannedAction};

const COMMAND_LINE_ID: &str = "command-line";

fn command_line_id() -> egui::Id {
    egui::Id::NULL.with(COMMAND_LINE_ID)
}

struct PendingOp {
    title: String,
    operation: Operation,
    plan: Vec<PlannedAction>,
    has_conflicts: bool,
    allow_overwrite: bool,
}

pub struct CommanderApp {
    pub state: AppState,
    pending: Option<PendingOp>,
    job: Option<JobHandle>,
    job_title: String,
}

impl CommanderApp {
    pub fn new(state: AppState) -> Self {
        Self {
            state,
            pending: None,
            job: None,
            job_title: String::new(),
        }
    }

    fn menu_bar(&mut self, ui: &mut egui::Ui) {
        ui.horizontal(|ui| {
            if ui.button("Archivo").clicked() {
                self.state.status = String::from("Archivo: propiedades (pendiente)");
            }
            if ui.button("Editar").clicked() {
                self.state.status =
                    String::from("F5 copiar · F6 mover · F8 borrar · Ctrl+R actualizar");
            }
            if ui.button("Comandos").clicked() {
                self.state.status = String::from("Comandos: escribe cm_… y pulsa Intro");
            }
            if ui.button("Opciones").clicked() {
                self.state.status =
                    String::from("Opciones: configuración desde RUSTCOMMANDER_CONFIG");
            }
            if ui.button("Ayuda").clicked() {
                self.state.status = format!(
                    "RustCommander — referencia Total Commander {}",
                    rc_core::REFERENCE_VERSION
                );
            }
        });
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

    /// Ejecuta la línea de comandos y devuelve el foco a los paneles.
    fn submit_command_line(&mut self, ui: &mut egui::Ui) {
        let line = std::mem::take(&mut self.state.command_line);
        if let Some(command) = rc_core::commands::parse(&line) {
            let exit = matches!(command, rc_core::Command::Exit);
            self.state.run_command(&command);
            if exit {
                ui.ctx().send_viewport_cmd(egui::ViewportCommand::Close);
            }
        }
        ui.memory_mut(|m| m.surrender_focus(command_line_id()));
    }

    fn shortcuts(&mut self, ui: &mut egui::Ui) {
        if self.pending.is_some() || self.job.is_some() {
            // Mientras hay un diálogo o una operación en curso no se procesan atajos.
            return;
        }
        let editing = ui.memory(|m| m.focused()) == Some(command_line_id());
        let mut enter = false;
        let mut escape = false;
        let mut refresh = false;
        let mut activate = false;
        let mut switch = false;
        let mut step = 0i32;
        let mut copy = false;
        let mut move_key = false;
        let mut delete = false;

        ui.input(|input| {
            enter = input.key_pressed(Key::Enter);
            escape = input.key_pressed(Key::Escape);
            refresh = input.key_pressed(Key::R) && input.modifiers.ctrl;
            activate = input.key_pressed(Key::Enter);
            switch = input.key_pressed(Key::Tab);
            copy = input.key_pressed(Key::F5);
            move_key = input.key_pressed(Key::F6);
            delete = input.key_pressed(Key::F8);
            if input.key_pressed(Key::ArrowDown) {
                step += 1;
            }
            if input.key_pressed(Key::ArrowUp) {
                step -= 1;
            }
        });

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

        if refresh {
            self.state.refresh_active();
            self.state.status = String::from("Panel actualizado");
        }
        if switch {
            self.state.active = self.state.active.other();
        }
        if step != 0 {
            self.state.move_selection(step);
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
        if activate {
            if self.state.command_line.trim().is_empty() {
                self.state.activate_selected();
            } else {
                self.submit_command_line(ui);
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
        if clicked.0 {
            self.state.active = PanelSide::Left;
        } else if clicked.1 {
            self.state.active = PanelSide::Right;
        }

        self.shortcuts(ui);
        self.confirm_dialog(ui);
        self.poll_job(ui);
    }
}
