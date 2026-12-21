//! Aplicación eframe: menú, dos paneles, línea de comandos, estado y
//! confirmación de operaciones de archivo.

use crate::panel;
use eframe::egui::{self, Key};
use rc_core::{AppState, Operation, OperationKind, PanelSide, PlannedAction};

struct PendingOp {
    title: String,
    operation: Operation,
    plan: Vec<PlannedAction>,
}

pub struct CommanderApp {
    pub state: AppState,
    pending: Option<PendingOp>,
}

impl CommanderApp {
    pub fn new(state: AppState) -> Self {
        Self {
            state,
            pending: None,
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
                self.state.status = String::from("Opciones: configuración desde RUSTCOMMANDER_CONFIG");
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
                self.pending = Some(PendingOp {
                    title: format!("{} — {} acción(es)", kind.label(), plan.len()),
                    operation,
                    plan,
                });
            }
            Err(error) => self.state.status = error,
        }
    }

    fn shortcuts(&mut self, ui: &mut egui::Ui) {
        let mut refresh = false;
        let mut activate = false;
        let mut switch = false;
        let mut step = 0i32;
        let mut copy = false;
        let mut move = false;
        let mut delete = false;

        ui.input(|input| {
            refresh = input.key_pressed(Key::R) && input.modifiers.ctrl;
            activate = input.key_pressed(Key::Enter);
            switch = input.key_pressed(Key::Tab);
            copy = input.key_pressed(Key::F5);
            move = input.key_pressed(Key::F6);
            delete = input.key_pressed(Key::F8);
            if input.key_pressed(Key::ArrowDown) {
                step += 1;
            }
            if input.key_pressed(Key::ArrowUp) {
                step -= 1;
            }
        });

        if self.pending.is_some() {
            // Mientras hay un diálogo abierto no se procesan otros atajos.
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
            let panel = self.state.active_panel_mut();
            let len = panel.entries.len();
            if len > 0 {
                let current = panel.selected.unwrap_or(0) as i32;
                let next = (current + step).rem_euclid(len as i32) as usize;
                panel.selected = Some(next);
            }
        }
        if copy {
            self.prepare(OperationKind::Copy);
        }
        if move {
            self.prepare(OperationKind::Move);
        }
        if delete {
            self.prepare(OperationKind::Delete);
        }
        if activate {
            let line = std::mem::take(&mut self.state.command_line);
            if let Some(command) = rc_core::commands::parse(&line) {
                let exit = matches!(command, rc_core::Command::Exit);
                self.state.run_command(&command);
                if exit {
                    ui.ctx().send_viewport_cmd(egui::ViewportCommand::Close);
                }
            } else {
                self.state.activate_selected();
            }
        }
    }

    fn confirm_dialog(&mut self, ui: &mut egui::Ui) {
        let mut accept = false;
        let mut cancel = false;
        if let Some(pending) = self.pending.as_ref() {
            let title = pending.title.clone();
            let kind = pending.operation.kind.label().to_owned();
            let destination = pending.operation.destination.clone();
            let rows: Vec<(String, String)> = pending
                .plan
                .iter()
                .map(|action| {
                    (
                        format!("{:?}", action.kind),
                        format!(
                            "{} → {}",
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
                    ui.separator();
                    egui::ScrollArea::vertical().max_height(260.0).show(ui, |ui| {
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
        if accept {
            if let Some(pending) = self.pending.take() {
                let total = pending.plan.len();
                let results = rc_core::ops::execute(&pending.plan);
                let failed = results.iter().filter(|r| r.is_err()).count();
                self.state.left.refresh();
                self.state.right.refresh();
                self.state.status = if failed == 0 {
                    format!("{}: {} acción(es) completadas", pending.operation.kind.label(), total)
                } else {
                    format!(
                        "{}: {} de {} acción(es) fallaron",
                        pending.operation.kind.label(),
                        failed,
                        total
                    )
                };
            }
        }
    }
}

impl eframe::App for CommanderApp {
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        self.shortcuts(ui);
        self.confirm_dialog(ui);

        egui::Panel::top("menu").show(ui, |ui| self.menu_bar(ui));
        egui::Panel::bottom("status").show(ui, |ui| {
            ui.horizontal(|ui| {
                ui.label("Línea de comandos:");
                ui.add_sized(
                    [ui.available_width(), 20.0],
                    egui::TextEdit::singleline(&mut self.state.command_line),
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

        egui::CentralPanel::default().show(ui, |ui| {
            ui.columns(2, |columns| {
                panel::draw(
                    &mut columns[0],
                    &mut self.state.left,
                    PanelSide::Left,
                    self.state.active == PanelSide::Left,
                );
                panel::draw(
                    &mut columns[1],
                    &mut self.state.right,
                    PanelSide::Right,
                    self.state.active == PanelSide::Right,
                );
            });
        });
    }
}
