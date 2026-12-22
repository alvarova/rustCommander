//! Un panel de archivos (equivalente a un `TFilePanel` de Total Commander).

use eframe::egui;
use rc_core::{EntryKind, PanelSide, PanelState, SortMode};

/// Dibuja un panel y devuelve `true` si el usuario seleccionó una fila.
pub fn draw(ui: &mut egui::Ui, panel: &mut PanelState, side: PanelSide, active: bool) -> bool {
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

    ui.horizontal(|ui| {
        for (label, mode) in [
            ("Nombre", SortMode::Name),
            ("Ext", SortMode::Extension),
            ("Tamaño", SortMode::Size),
            ("Fecha", SortMode::Modified),
        ] {
            if ui.selectable_label(panel.sort == mode, label).clicked() && panel.sort != mode {
                panel.sort = mode;
                panel.refresh();
            }
        }
    });

    if let Some(error) = &panel.error {
        ui.colored_label(egui::Color32::RED, error);
    }

    egui::ScrollArea::vertical()
        .id_salt(format!("panel-{side:?}"))
        .auto_shrink([false, false])
        .show(ui, |ui| {
            // Los nombres no deben envolverse: cada fila es una línea de TC.
            ui.style_mut().wrap_mode = Some(egui::TextWrapMode::Extend);
            let mut go_into = None;
            let mut row_clicked = false;
            egui::Grid::new(format!("grid-{side:?}"))
                .num_columns(2)
                .show(ui, |ui| {
                    for (index, entry) in panel.entries.iter().enumerate() {
                        let selected = panel.selected == Some(index);
                        let name = match entry.kind {
                            EntryKind::Directory => format!("[{}]", entry.name),
                            EntryKind::Symlink => format!("-> {}", entry.name),
                            EntryKind::File => entry.name.clone(),
                        };
                        let response = ui.selectable_label(selected, &name);
                        if response.clicked() {
                            panel.selected = Some(index);
                            row_clicked = true;
                        }
                        ui.label(
                            egui::RichText::new(format!("{:>10}", entry.display_size()))
                                .monospace(),
                        );
                        ui.end_row();
                        if response.double_clicked() && entry.kind != EntryKind::File {
                            go_into = Some(entry.path.clone());
                        }
                    }
                });
            if let Some(target) = go_into {
                panel.navigate(target);
            }
            row_clicked
        })
        .inner
}
