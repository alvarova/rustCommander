//! Panel de archivos: marco, navegación y tabla de columnas estables.
use crate::{
    favorites,
    theme::{self, Icon},
};
use eframe::egui::{self, Color32, Rect, Sense, Stroke};
use rc_core::{EntryKind, PanelSide, PanelState, SortMode};
use std::path::PathBuf;

const HEADER_H: f32 = 30.0;
const ROW_H: f32 = 24.0;
const MIN_TABLE_W: f32 = 540.0;

#[derive(Default)]
pub struct PanelAction {
    pub row_clicked: bool,
    pub opened_file: Option<PathBuf>,
    pub favorite_action: Option<favorites::Action>,
    /// Filas completas que caben en el área visible (paso de PgUp/PgDn).
    pub visible_rows: usize,
    #[cfg(test)]
    pub scroll_id: Option<egui::Id>,
}

#[cfg(test)]
pub(crate) fn row_test_id(side: PanelSide, index: usize) -> egui::Id {
    egui::Id::unique(format!("test-row-{side:?}-{index}"))
}

pub(crate) fn path_input_id(side: PanelSide) -> egui::Id {
    egui::Id::NULL.with(format!("path-input-{side:?}"))
}

#[cfg(test)]
pub(crate) fn path_test_id(side: PanelSide) -> egui::Id {
    egui::Id::unique(format!("test-path-{side:?}"))
}

fn columns(rect: Rect) -> [Rect; 3] {
    let size_x = rect.right() - 190.0;
    let date_x = rect.right() - 108.0;
    [
        Rect::from_min_max(rect.min, egui::pos2(size_x, rect.bottom())),
        Rect::from_min_max(
            egui::pos2(size_x, rect.top()),
            egui::pos2(date_x, rect.bottom()),
        ),
        Rect::from_min_max(egui::pos2(date_x, rect.top()), rect.max),
    ]
}

fn table_header(ui: &mut egui::Ui, rect: Rect, sort: SortMode) -> Option<SortMode> {
    let p = theme::palette(ui);
    ui.painter().rect_filled(rect, 0.0, p.raised);
    let mut selected = None;
    for (i, (label, mode)) in [
        ("Nombre", SortMode::Name),
        ("Tamaño", SortMode::Size),
        ("Modificado", SortMode::Modified),
    ]
    .into_iter()
    .enumerate()
    {
        let cell = columns(rect)[i];
        let response = ui.interact(cell, ui.scope_id().with(("sort", i)), Sense::click());
        let sorted = sort == mode;
        if sorted || response.hovered() {
            ui.painter()
                .rect_filled(cell, 0.0, if sorted { p.sorted } else { p.border });
        }
        theme::text(
            ui,
            cell.shrink2(egui::vec2(10.0, 0.0)),
            label,
            if sorted { Color32::WHITE } else { p.text },
            14.0,
            false,
        );
        if sorted {
            let c = egui::pos2(cell.right() - 14.0, cell.center().y);
            ui.painter().add(egui::Shape::line(
                vec![
                    c + egui::vec2(-4.0, 2.0),
                    c + egui::vec2(0.0, -2.0),
                    c + egui::vec2(4.0, 2.0),
                ],
                Stroke::new(1.0, p.muted),
            ));
        }
        ui.painter().line_segment(
            [cell.right_top(), cell.right_bottom()],
            Stroke::new(1.0, p.border),
        );
        if response.clicked() {
            selected = Some(mode);
        }
    }
    ui.painter().line_segment(
        [rect.left_bottom(), rect.right_bottom()],
        Stroke::new(1.0, p.border),
    );
    selected
}

pub fn draw(
    ui: &mut egui::Ui,
    panel: &mut PanelState,
    side: PanelSide,
    active: bool,
    favorites: &[rc_core::Favorite],
) -> PanelAction {
    theme::install(ui);
    let p = theme::palette(ui);
    let width = ui.available_width();
    let height = ui.available_height();
    egui::Frame::new()
        .fill(p.surface)
        .stroke(Stroke::new(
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
            ui.set_width((width - 20.0).max(0.0));
            ui.set_min_height((height - 20.0).max(0.0));
            ui.spacing_mut().item_spacing.y = 0.0;
            let title = match side {
                PanelSide::Left => "Izquierdo",
                PanelSide::Right => "Derecho",
            };
            let mut parent = false;
            let mut favorite_action = None;
            let mut favorite_clicked = false;
            ui.horizontal(|ui| {
                ui.set_height(28.0);
                ui.label(
                    egui::RichText::new(title)
                        .size(16.0)
                        .family(egui::FontFamily::Name("rc-bold".into())),
                );
                ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                    if active {
                        egui::Frame::new()
                            .fill(p.badge)
                            .stroke(Stroke::new(1.0, p.accent))
                            .corner_radius(4)
                            .inner_margin(egui::Margin::symmetric(7, 2))
                            .show(ui, |ui| {
                                ui.label(
                                    egui::RichText::new("ACTIVO").size(11.0).color(p.badge_text),
                                );
                            });
                        if theme::tool(ui, Icon::Up, "Ir arriba", panel.path.parent().is_some())
                            .clicked()
                            && panel.path.parent().is_some()
                        {
                            parent = true;
                        }
                    } else {
                        ui.label(egui::RichText::new("Drive / Path").color(p.muted));
                        theme::tool(ui, Icon::Drive, "", false);
                    }
                });
            });
            ui.add_space(5.0);
            ui.horizontal(|ui| {
                theme::tool(ui, Icon::Left, "", false);
                theme::tool(ui, Icon::Right, "", false);
                if theme::tool(ui, Icon::Up, "", panel.path.parent().is_some()).clicked()
                    && panel.path.parent().is_some()
                {
                    parent = true;
                }
                let (rect, _) =
                    ui.allocate_exact_size(egui::vec2(ui.available_width(), 28.0), Sense::hover());
                ui.painter().rect(
                    rect,
                    4.0,
                    p.input,
                    Stroke::new(1.0, p.border),
                    egui::StrokeKind::Inside,
                );
                let text_rect = Rect::from_min_max(
                    rect.min + egui::vec2(10.0, 4.0),
                    rect.max - egui::vec2(77.0, 4.0),
                );
                #[cfg(test)]
                ui.data_mut(|data| data.insert_temp(path_test_id(side), rect));
                let editing_before = panel.path_draft.is_some();
                let mut draft = panel
                    .path_draft
                    .take()
                    .unwrap_or_else(|| panel.path.to_string_lossy().into_owned());
                let edit = ui.put(
                    text_rect,
                    egui::TextEdit::singleline(&mut draft)
                        .id(path_input_id(side))
                        .frame(egui::Frame::NONE)
                        .text_color(p.text)
                        .font(egui::FontId::proportional(14.0)),
                );
                if edit.gained_focus() {
                    // Al entrar a editar, todo el texto queda seleccionado.
                    let mut state =
                        egui::text_edit::TextEditState::load(ui.ctx(), edit.id).unwrap_or_default();
                    state
                        .cursor
                        .set_char_range(Some(egui::text::CCursorRange::select_all_str(&draft)));
                    state.store(ui.ctx(), edit.id);
                }
                // El propio TextEdit pierde el foco con Enter/Escape durante
                // este mismo dibujo: hay que atender también `lost_focus`.
                if edit.has_focus() || edit.lost_focus() {
                    if ui.input(|i| i.key_pressed(egui::Key::Enter))
                        && (editing_before || edit.has_focus())
                    {
                        if let Err(error) = panel.navigate_location(&draft) {
                            panel.error = Some(error);
                        }
                        ui.memory_mut(|m| m.surrender_focus(edit.id));
                    } else if ui.input(|i| i.key_pressed(egui::Key::Escape))
                        && (editing_before || edit.has_focus())
                    {
                        ui.memory_mut(|m| m.surrender_focus(edit.id));
                    } else if edit.has_focus() {
                        panel.path_draft = Some(draft);
                    }
                }
                let button = Rect::from_min_max(
                    egui::pos2(rect.right() - 75.0, rect.top() + 1.0),
                    rect.max - egui::vec2(1.0, 1.0),
                );
                (favorite_clicked, favorite_action) = favorites::menu(ui, button, side, favorites);
            });
            ui.add_space(9.0);
            if parent && let Some(path) = panel.path.parent().map(PathBuf::from) {
                panel.navigate(path);
            }
            if let Some(error) = &panel.error {
                ui.colored_label(Color32::LIGHT_RED, error);
            }

            let selection_id = ui.make_persistent_id(format!("selection-{side:?}"));
            let selection = (panel.path.clone(), panel.selected, panel.filter.clone());
            let reveal = ui.data_mut(|data| {
                let changed = data
                    .get_temp::<(PathBuf, Option<usize>, String)>(selection_id)
                    .as_ref()
                    != Some(&selection);
                data.insert_temp(selection_id, selection);
                changed
            });
            let table_width = (ui.available_width() - 10.0).max(MIN_TABLE_W);
            let mut content_left = 0.0;
            let mut visible_rows = 0usize;
            let output = egui::ScrollArea::both()
                .id_salt(format!("panel-{side:?}"))
                .auto_shrink([false, false])
                .max_width(ui.available_width())
                .max_height(
                    (ui.available_height() - if panel.filter.is_empty() { 0.0 } else { 38.0 })
                        .max(0.0),
                )
                .scroll_bar_visibility(egui::scroll_area::ScrollBarVisibility::AlwaysVisible)
                .show(ui, |ui| {
                    content_left = ui.min_rect().left();
                    let outer_clip = ui.clip_rect();
                    let visible = Rect::from_min_max(
                        outer_clip.min + egui::vec2(0.0, HEADER_H),
                        outer_clip.max,
                    );
                    visible_rows = ((visible.height() / ROW_H) as usize).max(1);
                    ui.set_clip_rect(visible);
                    ui.spacing_mut().item_spacing = egui::Vec2::ZERO;
                    ui.allocate_exact_size(egui::vec2(table_width, HEADER_H), Sense::hover());
                    let mut action = PanelAction::default();
                    let mut go_into = None;
                    for (index, entry) in panel.entries.iter().enumerate() {
                        let (rect, response) =
                            ui.allocate_exact_size(egui::vec2(table_width, ROW_H), Sense::click());
                        #[cfg(test)]
                        ui.data_mut(|data| data.insert_temp(row_test_id(side, index), rect));
                        let cursor = panel.selected == Some(index);
                        let marked = panel.is_marked(index);
                        let fill = match (cursor, marked) {
                            (true, true) => Color32::from_rgb(70, 115, 65),
                            (true, false) => {
                                if active {
                                    p.cursor
                                } else {
                                    p.inactive_cursor
                                }
                            }
                            (false, true) => Color32::from_rgb(35, 110, 65),
                            (false, false) => {
                                if response.hovered() {
                                    p.raised
                                } else {
                                    Color32::TRANSPARENT
                                }
                            }
                        };
                        if ui.is_rect_visible(rect) {
                            ui.painter().rect_filled(rect, 2.0, fill);
                            if cursor && active {
                                ui.painter().rect_stroke(
                                    rect,
                                    2.0,
                                    Stroke::new(1.0, p.accent),
                                    egui::StrokeKind::Inside,
                                );
                            }
                            let cells = columns(rect);
                            let dir = entry.kind == EntryKind::Directory;
                            theme::icon(
                                ui.painter(),
                                Rect::from_center_size(
                                    egui::pos2(rect.left() + 12.0, rect.center().y),
                                    egui::vec2(15.0, 17.0),
                                ),
                                if dir { Icon::Folder } else { Icon::File },
                                if dir {
                                    Color32::from_rgb(222, 183, 106)
                                } else {
                                    p.text
                                },
                            );
                            let name = if dir {
                                format!("[{}]", entry.name)
                            } else {
                                entry.name.clone()
                            };
                            let color = if cursor || marked {
                                Color32::WHITE
                            } else {
                                p.text
                            };
                            let name_rect = Rect::from_min_max(
                                cells[0].min + egui::vec2(28.0, 0.0),
                                cells[0].max - egui::vec2(10.0, 0.0),
                            );
                            theme::text(ui, name_rect, &name, color, 14.0, false);
                            if entry.name != ".." {
                                theme::text(
                                    ui,
                                    cells[1].shrink2(egui::vec2(8.0, 0.0)),
                                    &entry.display_size(),
                                    color,
                                    14.0,
                                    true,
                                );
                                let date = entry.display_modified();
                                theme::text(
                                    ui,
                                    cells[2].shrink2(egui::vec2(8.0, 0.0)),
                                    date.split(' ').next().unwrap_or(""),
                                    color,
                                    14.0,
                                    true,
                                );
                            }
                        }
                        if cursor && reveal {
                            let dy = if rect.top() < visible.top() {
                                visible.top() - rect.top()
                            } else if rect.bottom() > visible.bottom() {
                                visible.bottom() - rect.bottom()
                            } else {
                                0.0
                            };
                            ui.scroll_with_delta_animation(
                                egui::vec2(0.0, dy),
                                egui::style::ScrollAnimation::none(),
                            );
                        }
                        if response.clicked() {
                            panel.selected = Some(index);
                            action.row_clicked = true;
                        }
                        if response.double_clicked() {
                            if entry.kind == EntryKind::Directory {
                                go_into = Some(entry.path.clone());
                            } else {
                                action.opened_file = Some(entry.path.clone());
                            }
                        }
                        response.on_hover_text(entry.path.to_string_lossy());
                    }
                    if let Some(path) = go_into {
                        panel.navigate(path);
                    }
                    action
                });
            // Cabecera fija en Y, pero ligada al mismo origen X que las filas.
            let header_rect = Rect::from_min_size(
                egui::pos2(content_left, output.inner_rect.top()),
                egui::vec2(table_width, HEADER_H),
            );
            let mut header_ui = ui.new_child(
                egui::UiBuilder::new()
                    .id_salt(format!("headers-{side:?}"))
                    .max_rect(header_rect),
            );
            header_ui.set_clip_rect(output.inner_rect.intersect(ui.clip_rect()));
            if let Some(sort) = table_header(&mut header_ui, header_rect, panel.sort) {
                panel.sort = sort;
                panel.refresh();
            }
            if !panel.filter.is_empty() {
                let width = (output.inner_rect.width() - 16.0).clamp(0.0, 300.0);
                let rect = Rect::from_min_size(
                    egui::pos2(
                        output.inner_rect.left() + 8.0,
                        output.inner_rect.bottom() + 4.0,
                    ),
                    egui::vec2(width, 30.0),
                );
                ui.painter().rect(
                    rect,
                    5.0,
                    p.input,
                    Stroke::new(1.0, p.accent),
                    egui::StrokeKind::Inside,
                );
                theme::text(
                    ui,
                    rect.shrink2(egui::vec2(8.0, 0.0)),
                    &format!("Filtro: {}  ({})", panel.filter, panel.entries.len()),
                    p.text,
                    14.0,
                    false,
                );
            }
            let mut action = output.inner;
            action.favorite_action = favorite_action;
            action.row_clicked |= favorite_clicked;
            action.visible_rows = visible_rows;
            #[cfg(test)]
            {
                action.scroll_id = Some(output.id);
            }
            action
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
                        let action = draw(&mut columns[i], &mut panels[i], side, i == 0, &[]);
                        let id = action.scroll_id.unwrap();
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

    #[test]
    fn moving_cursor_preserves_horizontal_scroll_in_both_panels() {
        let ctx = egui::Context::default();
        let mut panels = [fixture(), fixture()];
        for panel in &mut panels {
            for entry in &mut panel.entries {
                entry.name = format!("{}{}", entry.name, "nombre-largo-".repeat(30));
            }
        }
        for _ in 0..3 {
            frame(&ctx, &mut panels, vec![]);
        }
        // Revelar filas sucesivas no debe desplazar una lista ancha hacia la derecha.
        for index in [1, 2, 40, 99, 98, 1, 0] {
            for panel in &mut panels {
                panel.selected = Some(index);
            }
            frame(&ctx, &mut panels, vec![]);
            let (offsets, _) = frame(&ctx, &mut panels, vec![]);
            assert!(
                offsets.iter().all(|offset| offset.x.abs() < 0.5),
                "{offsets:?}"
            );
        }
        // El desplazamiento horizontal manual sí se conserva al cambiar de fila.
        for x in [100.0, 700.0] {
            frame(
                &ctx,
                &mut panels,
                vec![
                    egui::Event::PointerMoved(egui::pos2(x, 150.0)),
                    egui::Event::MouseWheel {
                        unit: egui::MouseWheelUnit::Point,
                        delta: egui::vec2(-150.0, 0.0),
                        phase: egui::TouchPhase::Move,
                        source: egui::MouseWheelSource::Unknown,
                        modifiers: egui::Modifiers::NONE,
                    },
                ],
            );
        }
        let mut before = [egui::Vec2::ZERO; 2];
        for _ in 0..30 {
            before = frame(&ctx, &mut panels, vec![]).0;
        }
        assert!(before.iter().all(|offset| offset.x > 20.0), "{before:?}");
        for index in [99, 0] {
            for panel in &mut panels {
                panel.selected = Some(index);
            }
            frame(&ctx, &mut panels, vec![]);
            let (after, _) = frame(&ctx, &mut panels, vec![]);
            for i in 0..2 {
                assert!(
                    (after[i].x - before[i].x).abs() < 0.5,
                    "panel {i}: {before:?} -> {after:?}"
                );
            }
        }
    }

    #[test]
    fn sorted_header_uses_white_text_in_light_and_dark_themes() {
        fn check(shape: &egui::epaint::Shape, count: &mut usize) {
            match shape {
                egui::epaint::Shape::Text(text) if text.galley.text() == "Nombre" => {
                    for section in &text.galley.job.sections {
                        assert_eq!(section.format.color, Color32::WHITE);
                    }
                    *count += 1;
                }
                egui::epaint::Shape::Vec(shapes) => {
                    for shape in shapes {
                        check(shape, count);
                    }
                }
                _ => {}
            }
        }
        for visuals in [egui::Visuals::light(), egui::Visuals::dark()] {
            let ctx = egui::Context::default();
            ctx.set_visuals(visuals);
            let mut panels = [fixture(), fixture()];
            for _ in 0..3 {
                frame(&ctx, &mut panels, vec![]);
            }
            let (_, output) = frame(&ctx, &mut panels, vec![]);
            let mut count = 0;
            for shape in output.shapes {
                check(&shape.shape, &mut count);
            }
            assert_eq!(count, 2);
        }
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
    fn headers_stay_fixed_and_long_names_are_elided_after_scrolling() {
        let ctx = egui::Context::default();
        let mut panels = [fixture(), fixture()];
        for panel in &mut panels {
            for entry in &mut panel.entries {
                entry.name = format!("{}{}", entry.name, "nombre-largo-".repeat(12));
            }
        }
        for _ in 0..3 {
            frame(&ctx, &mut panels, vec![]);
        }
        let (_, before) = frame(&ctx, &mut panels, vec![]);
        let mut initial = vec![];
        for shape in &before.shapes {
            text_positions(&shape.shape, "Nombre", &mut initial);
        }
        assert_eq!(initial.len(), 2);
        for panel in &mut panels {
            panel.selected = Some(99);
        }
        frame(&ctx, &mut panels, vec![]);
        let (_, after) = frame(&ctx, &mut panels, vec![]);
        let mut scrolled = vec![];
        for shape in &after.shapes {
            text_positions(&shape.shape, "Nombre", &mut scrolled);
        }
        assert_eq!(scrolled, initial);
        let mut elided = 0;
        fn count(shape: &egui::epaint::Shape, result: &mut usize) {
            match shape {
                egui::epaint::Shape::Text(text) if text.galley.job.text.starts_with("archivo-") => {
                    assert!(text.galley.elided);
                    *result += 1;
                }
                egui::epaint::Shape::Vec(shapes) => {
                    for shape in shapes {
                        count(shape, result);
                    }
                }
                _ => {}
            }
        }
        for shape in &after.shapes {
            count(&shape.shape, &mut elided);
        }
        assert!(elided > 0);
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
