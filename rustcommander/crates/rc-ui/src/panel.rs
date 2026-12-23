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
        egui::Button::new("")
            .left_text(egui::RichText::new(label).strong())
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

    // La selección la puede cambiar el teclado o un comando entre frames.
    // No perseguirla en cada frame: eso impediría explorar con rueda/barra.
    let selection_id = ui.make_persistent_id(format!("selection-{side:?}"));
    let selection = (panel.path.clone(), panel.selected);
    let reveal_cursor = ui.data_mut(|data| {
        let previous = data.get_temp::<(PathBuf, Option<usize>)>(selection_id);
        let changed = previous.as_ref() != Some(&selection);
        data.insert_temp(selection_id, selection);
        changed
    });
    ui.spacing_mut().scroll = egui::style::ScrollStyle::solid();
    egui::ScrollArea::both()
        .max_height(ui.available_height())
        .max_width(ui.available_width())
        .scroll_bar_visibility(egui::scroll_area::ScrollBarVisibility::AlwaysVisible)
        .id_salt(format!("panel-{side:?}"))
        .auto_shrink([false, false])
        .show_viewport(ui, |ui, viewport| {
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
                            egui::Button::new("")
                                .left_text(text)
                                .fill(fill)
                                .frame(true)
                                .stroke(egui::Stroke::NONE)
                                .min_size(egui::vec2(160.0, ROW_H)),
                        );
                        if cursor && reveal_cursor {
                            // Solo desplazar en vertical; conservar el scroll horizontal.
                            let mut target = response.rect;
                            target.min.x = ui.min_rect().left() + viewport.left();
                            target.max.x = ui.min_rect().left() + viewport.right();
                            ui.scroll_to_rect_animation(
                                target,
                                None,
                                egui::style::ScrollAnimation::none(),
                            );
                        }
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

#[cfg(test)]
mod tests {
    use super::*;
    use rc_core::Entry;

    fn fixture() -> PanelState {
        PanelState {
            path: PathBuf::from("/fixture"),
            entries: (0..100)
                .map(|i| {
                    let name = if i == 0 {
                        "a".into()
                    } else {
                        format!("archivo-{i:03}.txt")
                    };
                    Entry {
                        path: PathBuf::from("/fixture").join(&name),
                        name,
                        kind: EntryKind::File,
                        size: 0,
                        modified: None,
                    }
                })
                .collect(),
            selected: Some(0),
            ..PanelState::default()
        }
    }

    fn frame(
        ctx: &egui::Context,
        panels: &mut [PanelState; 2],
        events: Vec<egui::Event>,
    ) -> ([egui::Vec2; 2], egui::FullOutput) {
        let mut offsets = [egui::Vec2::ZERO; 2];
        let input = egui::RawInput {
            screen_rect: Some(egui::Rect::from_min_size(
                egui::Pos2::ZERO,
                egui::vec2(1000.0, 300.0),
            )),
            events,
            ..Default::default()
        };
        let mut output = ctx.run_ui(input, |ui| {
            egui::CentralPanel::default().show(ui, |ui| {
                ui.columns(2, |columns| {
                    for (i, side) in [PanelSide::Left, PanelSide::Right].into_iter().enumerate() {
                        let id = columns[i]
                            .make_persistent_id(egui::IdSalt::new(format!("panel-{side:?}")));
                        draw(&mut columns[i], &mut panels[i], side, i == 0);
                        offsets[i] = egui::scroll_area::State::load(ctx, id)
                            .unwrap()
                            .clamped_offset();
                    }
                });
            });
        });
        output.textures_delta.clear();
        (offsets, output)
    }

    #[test]
    fn cursor_scrolls_both_panels_down_and_back_up_independently() {
        let ctx = egui::Context::default();
        let mut panels = [fixture(), fixture()];
        for _ in 0..3 {
            frame(&ctx, &mut panels, vec![]);
        }
        panels[0].selected = Some(99);
        frame(&ctx, &mut panels, vec![]);
        let (offsets, _) = frame(&ctx, &mut panels, vec![]);
        assert!(offsets[0].y > 1000.0, "{offsets:?}");
        assert_eq!(offsets[1].y, 0.0);
        panels[1].selected = Some(99);
        frame(&ctx, &mut panels, vec![]);
        let (offsets, _) = frame(&ctx, &mut panels, vec![]);
        assert!(offsets[1].y > 1000.0, "{offsets:?}");
        panels[0].selected = Some(0);
        panels[1].selected = Some(0);
        frame(&ctx, &mut panels, vec![]);
        let (offsets, _) = frame(&ctx, &mut panels, vec![]);
        assert!(offsets.iter().all(|offset| offset.y < 50.0), "{offsets:?}");
    }

    #[test]
    fn manual_scroll_is_not_reset_to_unchanged_cursor() {
        let ctx = egui::Context::default();
        let mut panels = [fixture(), fixture()];
        for _ in 0..3 {
            frame(&ctx, &mut panels, vec![]);
        }
        let events = vec![
            egui::Event::PointerMoved(egui::pos2(100.0, 150.0)),
            egui::Event::MouseWheel {
                unit: egui::MouseWheelUnit::Point,
                delta: egui::vec2(0.0, -200.0),
                phase: egui::TouchPhase::Move,
                source: egui::MouseWheelSource::Unknown,
                modifiers: egui::Modifiers::NONE,
            },
        ];
        frame(&ctx, &mut panels, events);
        let mut offsets = [egui::Vec2::ZERO; 2];
        for _ in 0..15 {
            offsets = frame(&ctx, &mut panels, vec![]).0;
        }
        assert!(offsets[0].y > 50.0, "{offsets:?}");
        assert_eq!(offsets[1].y, 0.0);
        assert_eq!(panels[0].selected, Some(0));
    }

    fn text_positions(shape: &egui::epaint::Shape, name: &str, positions: &mut Vec<egui::Pos2>) {
        match shape {
            egui::epaint::Shape::Text(text) if text.galley.text() == name => {
                positions.push(text.pos)
            }
            egui::epaint::Shape::Vec(shapes) => {
                for shape in shapes {
                    text_positions(shape, name, positions);
                }
            }
            _ => {}
        }
    }

    #[test]
    fn short_and_long_names_have_same_left_edge_in_both_panels() {
        let ctx = egui::Context::default();
        let mut panels = [fixture(), fixture()];
        for _ in 0..3 {
            frame(&ctx, &mut panels, vec![]);
        }
        let (_, output) = frame(&ctx, &mut panels, vec![]);
        let mut short = vec![];
        let mut long = vec![];
        for shape in &output.shapes {
            text_positions(&shape.shape, "a", &mut short);
            text_positions(&shape.shape, "archivo-001.txt", &mut long);
        }
        assert_eq!(short.len(), 2);
        assert_eq!(long.len(), 2);
        for (a, b) in short.iter().zip(long.iter()) {
            assert!((a.x - b.x).abs() < 1.0, "{a:?} != {b:?}");
        }
    }
}
