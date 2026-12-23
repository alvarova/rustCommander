//! Un panel de archivos (equivalente a un `TFilePanel` de Total Commander).

use eframe::egui::{self, Color32};
use rc_core::{EntryKind, PanelSide, PanelState, SortMode};
use std::path::PathBuf;

const HEADER_H: f32 = 20.0;
const ROW_H: f32 = 18.0;

const CURSOR_ACTIVE: Color32 = Color32::from_rgb(35, 95, 170);
const CURSOR_INACTIVE: Color32 = Color32::from_rgb(82, 82, 82);
const MARKED: Color32 = Color32::from_rgb(35, 125, 65);
const MARKED_CURSOR: Color32 = Color32::from_rgb(100, 145, 55);
const HEADER_SORTED: Color32 = Color32::from_rgb(45, 80, 120);

/// Acción producida por el ratón en un panel.
#[derive(Default)]
pub struct PanelAction {
    /// El usuario pulsó una fila: activa ese panel para los atajos.
    pub row_clicked: bool,
    /// Doble clic sobre un archivo o enlace: abrir externamente.
    pub opened_file: Option<PathBuf>,
}

fn header_cell(ui: &mut egui::Ui, label: &str, sorted: bool, min_width: f32) -> bool {
    let fill = if sorted {
        HEADER_SORTED
    } else {
        Color32::TRANSPARENT
    };
    ui.add(
        egui::Button::new(egui::RichText::new(label).strong())
            .fill(fill)
            .min_size(egui::vec2(min_width, HEADER_H)),
    )
    .clicked()
}

/// Dibuja un panel con cabecera y filas alineadas en un mismo `Grid`: las cuatro
/// columnas comparten anchos y viewport, por lo que nunca se desacoplan.
pub fn draw(
    ui: &mut egui::Ui,
    panel: &mut PanelState,
    side: PanelSide,
    active: bool,
) -> PanelAction {
    ui.style_mut().wrap_mode = Some(egui::TextWrapMode::Extend);
    let header = format!(
        "{}  {}",
        match side {
            PanelSide::Left => "Izquierdo",
            PanelSide::Right => "Derecho",
        },
        panel.path.to_string_lossy()
    );
    ui.colored_label(
        if active {
            egui::Color32::from_rgb(120, 200, 255)
        } else {
            egui::Color32::GRAY
        },
        header,
    );

    if let Some(error) = &panel.error {
        ui.colored_label(egui::Color32::RED, error);
    }

    egui::ScrollArea::both()
        .id_salt(format!("panel-{side:?}"))
        .auto_shrink([false, false])
        .show(ui, |ui| {
            let mut go_into = None;
            let mut opened_file = None;
            let mut row_clicked = false;
            let mut sort_changed = false;
            egui::Grid::new(format!("grid-{side:?}"))
                .num_columns(4)
                .striped(false)
                .show(ui, |ui| {
                    sort_changed |= header_cell(ui, "Nombre", panel.sort == SortMode::Name, 160.0)
                        && {
                            panel.sort = SortMode::Name;
                            true
                        };
                    sort_changed |= header_cell(ui, "Ext", panel.sort == SortMode::Extension, 40.0)
                        && {
                            panel.sort = SortMode::Extension;
                            true
                        };
                    sort_changed |= header_cell(ui, "Tamaño", panel.sort == SortMode::Size, 60.0)
                        && {
                            panel.sort = SortMode::Size;
                            true
                        };
                    sort_changed |=
                        header_cell(ui, "Fecha", panel.sort == SortMode::Modified, 120.0) && {
                            panel.sort = SortMode::Modified;
                            true
                        };
                    ui.end_row();

                    for (index, entry) in panel.entries.iter().enumerate() {
                        let cursor = panel.selected == Some(index);
                        let marked = panel.is_marked(index);
                        let fill = match (cursor, marked) {
                            (true, true) => MARKED_CURSOR,
                            (true, false) => {
                                if active {
                                    CURSOR_ACTIVE
                                } else {
                                    CURSOR_INACTIVE
                                }
                            }
                            (false, true) => MARKED,
                            (false, false) => Color32::TRANSPARENT,
                        };
                        let name = match entry.kind {
                            EntryKind::Directory => format!("[{}]", entry.name),
                            EntryKind::Symlink => format!("-> {}", entry.name),
                            EntryKind::File => entry.name.clone(),
                        };
                        let text = if marked || cursor {
                            egui::RichText::new(name).color(Color32::WHITE)
                        } else {
                            egui::RichText::new(name)
                        };
                        let response = ui.add(
                            egui::Button::new(text)
                                .fill(fill)
                                .frame(marked || cursor)
                                .min_size(egui::vec2(160.0, ROW_H)),
                        );
                        if response.clicked() {
                            panel.selected = Some(index);
                            row_clicked = true;
                        }
                        if response.double_clicked() {
                            if entry.kind == EntryKind::Directory {
                                go_into = Some(entry.path.clone());
                            } else {
                                opened_file = Some(entry.path.clone());
                            }
                        }
                        ui.label(entry.extension());
                        ui.label(egui::RichText::new(entry.display_size()).monospace());
                        ui.label(entry.display_modified());
                        ui.end_row();
                    }
                });
            if sort_changed {
                panel.refresh();
            }
            if let Some(target) = go_into {
                panel.navigate(target);
            }
            PanelAction {
                row_clicked,
                opened_file,
            }
        })
        .inner
}
