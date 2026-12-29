//! Menú anclado a la barra de ruta y edición modal de favoritos.
use crate::theme::{self, Icon};
use eframe::egui::{self, Color32, Rect, Sense, Stroke};
use rc_core::{Favorite, PanelSide, PanelState, favorites};
use std::path::PathBuf;

pub enum Action {
    Save,
    Open(usize),
    Manage,
}

pub fn menu(
    ui: &mut egui::Ui,
    rect: Rect,
    side: PanelSide,
    entries: &[Favorite],
) -> (bool, Option<Action>) {
    let p = theme::palette(ui);
    let button = ui.interact(
        rect,
        ui.make_persistent_id(("favorites-menu", side as u8)),
        Sense::click(),
    );
    let gold = if ui.visuals().dark_mode {
        Color32::from_rgb(251, 201, 67)
    } else {
        Color32::from_rgb(151, 108, 0)
    };
    if button.hovered() {
        ui.painter().rect_filled(rect, 4.0, p.border);
    }
    let center = |offset: f32| {
        Rect::from_center_size(
            egui::pos2(rect.right() - offset, rect.center().y),
            egui::Vec2::splat(18.0),
        )
    };
    theme::icon(ui.painter(), center(61.0), Icon::Star, gold);
    theme::icon(ui.painter(), center(41.0), Icon::Down, p.muted);
    ui.painter().line_segment(
        [
            egui::pos2(rect.right() - 27.0, rect.top() + 4.0),
            egui::pos2(rect.right() - 27.0, rect.bottom() - 4.0),
        ],
        Stroke::new(1.0, p.border),
    );
    theme::icon(ui.painter(), center(14.0), Icon::FolderOutline, p.text);
    #[cfg(test)]
    test_rect(ui, &format!("favorites-button-{side:?}"), rect);
    let mut action = None;
    egui::Popup::menu(&button)
        .align(egui::RectAlign::BOTTOM_END)
        .gap(5.0)
        .width(300.0)
        .show(|ui| {
            ui.set_width(300.0);
            let save = menu_row(ui, Icon::Star, gold, "Guardar ubicación actual…");
            #[cfg(test)]
            test_rect(ui, "favorites-save-menu", save.rect);
            if save.clicked() {
                action = Some(Action::Save);
                ui.close();
            }
            ui.separator();
            ui.label(egui::RichText::new("Favoritos").strong().color(p.muted));
            if entries.is_empty() {
                ui.weak("Todavía no hay favoritos.");
            }
            egui::ScrollArea::vertical()
                .max_height(260.0)
                .show(ui, |ui| {
                    for (index, entry) in entries.iter().enumerate() {
                        let (row, response) = ui.allocate_exact_size(
                            egui::vec2(ui.available_width(), 43.0),
                            Sense::click(),
                        );
                        if response.hovered() {
                            ui.painter().rect_filled(row, 4.0, p.border);
                        }
                        theme::icon(
                            ui.painter(),
                            Rect::from_center_size(
                                egui::pos2(row.left() + 13.0, row.center().y),
                                egui::Vec2::splat(17.0),
                            ),
                            Icon::Star,
                            gold,
                        );
                        let text_left = row.left() + 29.0;
                        let text_right = row.right() - 22.0;
                        theme::text(
                            ui,
                            Rect::from_min_max(
                                egui::pos2(text_left, row.top()),
                                egui::pos2(text_right, row.top() + 21.0),
                            ),
                            &entry.name,
                            p.text,
                            14.0,
                            false,
                        );
                        theme::text(
                            ui,
                            Rect::from_min_max(
                                egui::pos2(text_left, row.top() + 20.0),
                                egui::pos2(text_right, row.bottom()),
                            ),
                            &entry.path.to_string_lossy(),
                            p.muted,
                            12.0,
                            false,
                        );
                        if !entry.note.is_empty() {
                            let info = egui::pos2(row.right() - 10.0, row.center().y);
                            ui.painter()
                                .circle_stroke(info, 7.0, Stroke::new(1.0, p.muted));
                            ui.painter().text(
                                info,
                                egui::Align2::CENTER_CENTER,
                                "i",
                                egui::FontId::proportional(12.0),
                                p.muted,
                            );
                        }
                        #[cfg(test)]
                        test_rect(ui, &format!("favorites-open-{index}"), row);
                        if response.clicked() {
                            action = Some(Action::Open(index));
                            ui.close();
                        }
                        response.on_hover_text(format!("{}\n{}", entry.path.display(), entry.note));
                    }
                });
            ui.separator();
            let manage = menu_row(ui, Icon::Settings, p.muted, "Administrar favoritos…");
            #[cfg(test)]
            test_rect(ui, "favorites-manage-menu", manage.rect);
            if manage.clicked() {
                action = Some(Action::Manage);
                ui.close();
            }
        });
    let clicked = button.clicked();
    button.on_hover_text("Favoritos y ubicaciones guardadas");
    (clicked, action)
}

fn menu_row(ui: &mut egui::Ui, icon: Icon, color: Color32, label: &str) -> egui::Response {
    let p = theme::palette(ui);
    let (rect, response) =
        ui.allocate_exact_size(egui::vec2(ui.available_width(), 32.0), Sense::click());
    if response.hovered() {
        ui.painter().rect_filled(rect, 4.0, p.border);
    }
    theme::icon(
        ui.painter(),
        Rect::from_center_size(
            egui::pos2(rect.left() + 13.0, rect.center().y),
            egui::Vec2::splat(19.0),
        ),
        icon,
        color,
    );
    theme::text(
        ui,
        Rect::from_min_max(egui::pos2(rect.left() + 29.0, rect.top()), rect.max),
        label,
        p.text,
        14.0,
        false,
    );
    response.on_hover_cursor(egui::CursorIcon::PointingHand)
}

struct Draft {
    index: Option<usize>,
    name: String,
    path: String,
    note: String,
    manager: bool,
    error: Option<String>,
    focus: bool,
}

enum Dialog {
    Edit(Draft),
    Manage(Option<String>),
}

pub struct FavoritesUi {
    pub entries: Vec<Favorite>,
    file: Option<PathBuf>,
    load_error: Option<String>,
    dialog: Option<Dialog>,
}

impl FavoritesUi {
    pub fn new(file: Option<PathBuf>) -> Self {
        let result = file
            .as_ref()
            .ok_or_else(|| "No se encontró una carpeta de configuración".to_owned())
            .and_then(|path| {
                favorites::load(path).map_err(|e| format!("No se pudieron leer los favoritos: {e}"))
            });
        let (entries, load_error) = match result {
            Ok(entries) => (entries, None),
            Err(error) => (Vec::new(), Some(error)),
        };
        Self {
            entries,
            file,
            load_error,
            dialog: None,
        }
    }

    pub fn is_open(&self) -> bool {
        self.dialog.is_some()
    }

    fn commit(&mut self, entries: Vec<Favorite>) -> Result<(), String> {
        if let Some(error) = &self.load_error {
            return Err(error.clone());
        }
        let path = self.file.as_ref().ok_or("No hay archivo de favoritos")?;
        favorites::save(path, &entries)
            .map_err(|e| format!("No se pudieron guardar los favoritos: {e}"))?;
        self.entries = entries;
        Ok(())
    }

    fn edit(&mut self, index: usize, manager: bool) {
        if let Some(entry) = self.entries.get(index) {
            self.dialog = Some(Dialog::Edit(Draft {
                index: Some(index),
                name: entry.name.clone(),
                path: entry.path.to_string_lossy().into_owned(),
                note: entry.note.clone(),
                manager,
                error: None,
                focus: true,
            }));
        }
    }

    pub fn handle(&mut self, action: Action, panel: &mut PanelState) -> Option<String> {
        match action {
            Action::Save => {
                let path = match std::path::absolute(&panel.path) {
                    Ok(path) => path,
                    Err(error) => return Some(format!("Ruta no válida: {error}")),
                };
                if let Some(index) = self.entries.iter().position(|e| e.path == path) {
                    self.edit(index, false);
                } else {
                    let Some(location) = path.to_str() else {
                        return Some("No se puede guardar una ruta que no sea Unicode".into());
                    };
                    self.dialog = Some(Dialog::Edit(Draft {
                        index: None,
                        name: path
                            .file_name()
                            .and_then(|s| s.to_str())
                            .unwrap_or(location)
                            .to_owned(),
                        path: location.to_owned(),
                        note: String::new(),
                        manager: false,
                        error: None,
                        focus: true,
                    }));
                }
                None
            }
            Action::Open(index) => {
                let entry = self.entries.get(index)?;
                // No sustituir el panel si el recurso ahora está inaccesible.
                let mut candidate = panel.clone();
                candidate.path_draft = None;
                candidate.navigate(entry.path.clone());
                if let Some(error) = candidate.error {
                    return Some(format!("No se pudo abrir {}: {error}", entry.name));
                }
                *panel = candidate;
                Some(format!("Favorito: {}", entry.name))
            }
            Action::Manage => {
                self.dialog = Some(Dialog::Manage(None));
                None
            }
        }
    }

    pub fn show(&mut self, ui: &mut egui::Ui) -> Option<String> {
        let dialog = self.dialog.take()?;
        let width = (ui.ctx().content_rect().width() - 40.0).clamp(220.0, 470.0);
        let p = theme::palette(ui);
        let mut status = None;
        match dialog {
            Dialog::Edit(mut draft) => {
                let mut save = false;
                let mut cancel = false;
                let modal = egui::Modal::new(egui::Id::unique("favorite-editor"))
                    .backdrop_color(Color32::from_black_alpha(45))
                    .show(ui.ctx(), |ui| {
                        ui.set_width(width);
                        ui.horizontal(|ui| {
                            ui.heading(if draft.index.is_some() {
                                "Editar favorito"
                            } else {
                                "Guardar ubicación"
                            });
                            ui.with_layout(
                                egui::Layout::right_to_left(egui::Align::Center),
                                |ui| {
                                    cancel |= ui.button("×").clicked();
                                },
                            );
                        });
                        ui.separator();
                        let name = egui::Grid::new("favorite-fields")
                            .num_columns(2)
                            .spacing(egui::vec2(10.0, 8.0))
                            .show(ui, |ui| {
                                let field_w = (width - 118.0).max(100.0);
                                ui.label("Nombre");
                                let name = ui.add_sized(
                                    [field_w, 26.0],
                                    egui::TextEdit::singleline(&mut draft.name),
                                );
                                #[cfg(test)]
                                test_rect(ui, "favorite-name", name.rect);
                                if draft.focus {
                                    name.request_focus();
                                    let mut state =
                                        egui::text_edit::TextEditState::load(ui.ctx(), name.id)
                                            .unwrap_or_default();
                                    state.cursor.set_char_range(Some(
                                        egui::text::CCursorRange::select_all_str(&draft.name),
                                    ));
                                    state.store(ui.ctx(), name.id);
                                    draft.focus = false;
                                }
                                ui.end_row();
                                ui.label("Ubicación");
                                ui.add_sized(
                                    [field_w, 26.0],
                                    egui::TextEdit::singleline(&mut draft.path)
                                        .interactive(draft.index.is_some()),
                                );
                                ui.end_row();
                                ui.label("Nota (opcional)");
                                let note = ui.add_sized(
                                    [field_w, 66.0],
                                    egui::TextEdit::multiline(&mut draft.note)
                                        .hint_text("Información útil de esta ubicación")
                                        .desired_rows(3),
                                );
                                #[cfg(test)]
                                test_rect(ui, "favorite-note", note.rect);
                                #[cfg(not(test))]
                                let _ = note;
                                ui.end_row();
                                name
                            })
                            .inner;
                        if let Some(error) = draft.error.as_ref().or(self.load_error.as_ref()) {
                            ui.colored_label(Color32::LIGHT_RED, error);
                        }
                        ui.add_space(5.0);
                        ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                            let button = ui.add_enabled(
                                self.load_error.is_none(),
                                egui::Button::new(
                                    egui::RichText::new("Guardar favorito").color(Color32::WHITE),
                                )
                                .fill(p.cursor),
                            );
                            #[cfg(test)]
                            test_rect(ui, "favorite-save", button.rect);
                            save = button.clicked()
                                || (name.lost_focus()
                                    && ui.input(|i| i.key_pressed(egui::Key::Enter)));
                            cancel |= ui.button("Cancelar").clicked();
                        });
                    });
                cancel |= modal.should_close();
                if cancel {
                    if draft.manager {
                        self.dialog = Some(Dialog::Manage(None));
                    }
                } else if save {
                    let mut entries = self.entries.clone();
                    let entry = Favorite {
                        name: draft.name.trim().to_owned(),
                        path: PathBuf::from(&draft.path),
                        note: draft.note.clone(),
                    };
                    if let Some(index) = draft.index {
                        entries[index] = entry;
                    } else {
                        entries.push(entry);
                    }
                    match self.commit(entries) {
                        Ok(()) => {
                            status = Some("Favorito guardado".into());
                            if draft.manager {
                                self.dialog = Some(Dialog::Manage(None));
                            }
                        }
                        Err(error) => {
                            draft.error = Some(error);
                            self.dialog = Some(Dialog::Edit(draft));
                        }
                    }
                } else {
                    self.dialog = Some(Dialog::Edit(draft));
                }
            }
            Dialog::Manage(mut error) => {
                let mut edit = None;
                let mut remove = None;
                let mut close = false;
                let modal = egui::Modal::new(egui::Id::unique("favorite-manager"))
                    .backdrop_color(Color32::from_black_alpha(45))
                    .show(ui.ctx(), |ui| {
                        ui.set_width(width);
                        ui.heading("Administrar favoritos");
                        ui.weak("Compartidos entre los dos paneles");
                        ui.separator();
                        if self.entries.is_empty() {
                            ui.weak("Todavía no hay favoritos.");
                        }
                        egui::ScrollArea::vertical()
                            .max_height(310.0)
                            .show(ui, |ui| {
                                for (index, entry) in self.entries.iter().enumerate() {
                                    ui.push_id(index, |ui| {
                                        ui.horizontal(|ui| {
                                            let label_width = (width - 160.0).max(80.0);
                                            ui.vertical(|ui| {
                                                ui.set_width(label_width);
                                                ui.add(
                                                    egui::Label::new(
                                                        egui::RichText::new(&entry.name).strong(),
                                                    )
                                                    .truncate(),
                                                );
                                                ui.add(
                                                    egui::Label::new(entry.path.to_string_lossy())
                                                        .truncate(),
                                                )
                                                .on_hover_text(entry.path.display().to_string());
                                                if !entry.note.is_empty() {
                                                    ui.add(
                                                        egui::Label::new(
                                                            egui::RichText::new(&entry.note)
                                                                .color(p.muted),
                                                        )
                                                        .truncate(),
                                                    )
                                                    .on_hover_text(&entry.note);
                                                }
                                            });
                                            let button = ui.button("Editar");
                                            #[cfg(test)]
                                            test_rect(
                                                ui,
                                                &format!("favorite-edit-{index}"),
                                                button.rect,
                                            );
                                            if button.clicked() {
                                                edit = Some(index);
                                            }
                                            let button = ui.button("Quitar");
                                            #[cfg(test)]
                                            test_rect(
                                                ui,
                                                &format!("favorite-remove-{index}"),
                                                button.rect,
                                            );
                                            if button
                                                .on_hover_text("Quita el favorito, no la carpeta")
                                                .clicked()
                                            {
                                                remove = Some(index);
                                            }
                                        });
                                        ui.separator();
                                    });
                                }
                            });
                        if let Some(error) = error.as_ref().or(self.load_error.as_ref()) {
                            ui.colored_label(Color32::LIGHT_RED, error);
                        }
                        ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                            close = ui.button("Cerrar").clicked();
                        });
                    });
                if close || modal.should_close() {
                    // Cerrar solo el gestor, sin alterar las carpetas.
                } else if let Some(index) = edit {
                    self.edit(index, true);
                } else {
                    if let Some(index) = remove {
                        let mut entries = self.entries.clone();
                        entries.remove(index);
                        match self.commit(entries) {
                            Ok(()) => {
                                status = Some("Favorito quitado; carpeta intacta".into());
                                error = None;
                            }
                            Err(message) => error = Some(message),
                        }
                    }
                    self.dialog = Some(Dialog::Manage(error));
                }
            }
        }
        status
    }
}

#[cfg(test)]
pub(crate) fn test_rect(ui: &egui::Ui, name: &str, rect: Rect) {
    ui.data_mut(|d| d.insert_temp(egui::Id::unique(name), rect));
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn unavailable_favorite_keeps_current_path_and_bad_store_is_not_overwritten() {
        let base = std::env::temp_dir().join(format!(
            "rc-favorite-error-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        std::fs::create_dir_all(&base).unwrap();
        let file = base.join("favorites.tsv");
        let missing = Favorite {
            name: "No disponible".into(),
            path: base.join("missing"),
            note: String::new(),
        };
        favorites::save(&file, std::slice::from_ref(&missing)).unwrap();
        let mut ui = FavoritesUi::new(Some(file.clone()));
        let mut panel = PanelState::new(base.clone());
        panel.refresh();
        let before = panel.entries.clone();
        let message = ui.handle(Action::Open(0), &mut panel).unwrap();
        assert!(message.contains("No se pudo abrir"));
        assert_eq!(panel.path, base);
        assert_eq!(panel.entries, before);
        std::fs::write(&file, "malformado").unwrap();
        let mut ui = FavoritesUi::new(Some(file.clone()));
        assert!(ui.commit(vec![missing]).is_err());
        assert_eq!(std::fs::read_to_string(file).unwrap(), "malformado");
        std::fs::remove_dir_all(base).unwrap();
    }
}
