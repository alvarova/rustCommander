//! Identidad visual nativa RC-013; iconos vectoriales y fuente de títulos embebida.
use eframe::egui::{self, Color32, FontId, Pos2, Rect, Response, Sense, Stroke, Vec2};

#[derive(Clone, Copy)]
pub struct Palette {
    pub canvas: Color32,
    pub surface: Color32,
    pub raised: Color32,
    pub input: Color32,
    pub border: Color32,
    pub text: Color32,
    pub muted: Color32,
    pub disabled: Color32,
    pub accent: Color32,
    pub cursor: Color32,
    pub inactive_cursor: Color32,
    pub sorted: Color32,
    pub badge: Color32,
    pub badge_text: Color32,
}

pub fn palette(ui: &egui::Ui) -> Palette {
    if ui.visuals().dark_mode {
        Palette {
            canvas: Color32::from_rgb(31, 31, 31),
            surface: Color32::from_rgb(37, 37, 37),
            raised: Color32::from_rgb(43, 43, 43),
            input: Color32::from_rgb(30, 30, 30),
            border: Color32::from_rgb(65, 65, 65),
            text: Color32::from_rgb(235, 235, 235),
            muted: Color32::from_rgb(173, 176, 179),
            disabled: Color32::from_rgb(112, 115, 119),
            accent: Color32::from_rgb(80, 139, 186),
            cursor: Color32::from_rgb(42, 108, 160),
            inactive_cursor: Color32::from_rgb(70, 70, 70),
            sorted: Color32::from_rgb(45, 45, 45),
            badge: Color32::from_rgb(40, 77, 89),
            badge_text: Color32::from_rgb(160, 223, 229),
        }
    } else {
        Palette {
            canvas: Color32::from_rgb(230, 233, 237),
            surface: Color32::from_rgb(248, 249, 250),
            raised: Color32::from_rgb(238, 241, 244),
            input: Color32::WHITE,
            border: Color32::from_rgb(192, 199, 207),
            text: Color32::from_rgb(35, 42, 50),
            muted: Color32::from_rgb(86, 96, 108),
            disabled: Color32::from_rgb(126, 134, 144),
            accent: Color32::from_rgb(50, 107, 154),
            cursor: Color32::from_rgb(35, 95, 151),
            inactive_cursor: Color32::from_rgb(91, 99, 108),
            sorted: Color32::from_rgb(45, 80, 120),
            badge: Color32::from_rgb(213, 236, 239),
            badge_text: Color32::from_rgb(31, 87, 99),
        }
    }
}

/// Aplicar una vez por tema; respetar el selector claro/oscuro/sistema y el INI.
pub fn install(ui: &mut egui::Ui) {
    let dark = ui.visuals().dark_mode;
    let id = egui::Id::unique("rc-theme-installed");
    if ui.data(|data| data.get_temp::<bool>(id)) == Some(dark) {
        return;
    }
    let p = palette(ui);
    let font_id = egui::Id::unique("rc-fonts-installed");
    if !ui
        .data(|data| data.get_temp::<bool>(font_id))
        .unwrap_or(false)
    {
        let mut fonts = egui::FontDefinitions::default();
        fonts.font_data.insert(
            "rc-bold".into(),
            egui::FontData::from_static(include_bytes!("../assets/fonts/DejaVuSans-Bold.ttf"))
                .into(),
        );
        fonts.families.insert(
            egui::FontFamily::Name("rc-bold".into()),
            vec!["rc-bold".into()],
        );
        ui.ctx().set_fonts(fonts);
        ui.data_mut(|data| data.insert_temp(font_id, true));
    }
    ui.ctx().global_style_mut(|style| {
        style
            .text_styles
            .insert(egui::TextStyle::Body, FontId::proportional(14.0));
        style
            .text_styles
            .insert(egui::TextStyle::Button, FontId::proportional(14.0));
        style
            .text_styles
            .insert(egui::TextStyle::Small, FontId::proportional(12.0));
        style.spacing.item_spacing = egui::vec2(8.0, 5.0);
        style.spacing.button_padding = egui::vec2(9.0, 4.0);
        style.spacing.interact_size.y = 26.0;
        style.spacing.scroll = egui::style::ScrollStyle::solid();
        style.spacing.scroll.bar_width = 7.0;
        style.spacing.scroll.bar_inner_margin = 2.0;
        style.spacing.scroll.bar_outer_margin = 1.0;
        style.spacing.scroll.content_margin = egui::Margin::ZERO;
        style.visuals.override_text_color = Some(p.text);
        style.visuals.weak_text_color = Some(p.muted);
        style.visuals.panel_fill = p.canvas;
        style.visuals.window_fill = p.raised;
        style.visuals.window_stroke = Stroke::new(1.0, p.border);
        style.visuals.window_corner_radius = 8.into();
        style.visuals.extreme_bg_color = p.input;
        style.visuals.text_edit_bg_color = Some(p.input);
        style.visuals.selection.bg_fill = p.cursor;
        style.visuals.selection.stroke = Stroke::new(1.0, Color32::WHITE);
        for widget in [
            &mut style.visuals.widgets.noninteractive,
            &mut style.visuals.widgets.inactive,
            &mut style.visuals.widgets.hovered,
            &mut style.visuals.widgets.active,
            &mut style.visuals.widgets.open,
        ] {
            widget.corner_radius = 4.into();
            widget.fg_stroke = Stroke::new(1.0, p.text);
            widget.bg_stroke = Stroke::new(1.0, p.border);
        }
        style.visuals.widgets.noninteractive.bg_fill = p.surface;
        style.visuals.widgets.noninteractive.weak_bg_fill = p.surface;
        style.visuals.widgets.inactive.bg_fill = p.raised;
        style.visuals.widgets.inactive.weak_bg_fill = Color32::TRANSPARENT;
        style.visuals.widgets.hovered.bg_fill = p.border;
        style.visuals.widgets.hovered.weak_bg_fill = p.border;
        style.visuals.widgets.active.bg_fill = p.cursor;
        style.visuals.widgets.active.weak_bg_fill = p.cursor;
        style.visuals.widgets.open.bg_fill = p.border;
        style.visuals.widgets.open.weak_bg_fill = p.border;
    });
    // El Ui raíz ya existía antes de cambiar el estilo global.
    *ui.style_mut() = (*ui.ctx().global_style()).clone();
    ui.data_mut(|data| data.insert_temp(id, dark));
}

#[derive(Clone, Copy)]
pub enum Icon {
    Folder,
    FolderOutline,
    Star,
    Settings,
    Down,
    FolderAdd,
    File,
    Copy,
    Move,
    Delete,
    Search,
    Refresh,
    Terminal,
    Swap,
    Left,
    Right,
    Up,
    Drive,
    Connect,
    Minimize,
    Maximize,
    Close,
    Brand,
}

/// Iconos vectoriales: geometría consistente y sin depender de glifos del sistema.
pub fn icon(painter: &egui::Painter, rect: Rect, kind: Icon, color: Color32) {
    let r = rect.shrink(1.0);
    let at = |x: f32, y: f32| egui::pos2(r.left() + x * r.width(), r.top() + y * r.height());
    let stroke = Stroke::new(1.25, color);
    let line = |a: (f32, f32), b: (f32, f32)| {
        painter.line_segment([at(a.0, a.1), at(b.0, b.1)], stroke);
    };
    let box_at = |a: (f32, f32), b: (f32, f32), fill: Color32| {
        painter.rect(
            Rect::from_min_max(at(a.0, a.1), at(b.0, b.1)),
            2.0,
            fill,
            stroke,
            egui::StrokeKind::Inside,
        );
    };
    match kind {
        Icon::Star => {
            let points: Vec<_> = (0..=10)
                .map(|i| {
                    let angle = i as f32 * std::f32::consts::PI / 5.0 - std::f32::consts::FRAC_PI_2;
                    let radius = if i % 2 == 0 { 0.49 } else { 0.22 };
                    at(0.5 + radius * angle.cos(), 0.5 + radius * angle.sin())
                })
                .collect();
            painter.add(egui::Shape::line(points, stroke));
        }
        Icon::Settings => {
            for (y, x) in [(0.25, 0.33), (0.5, 0.68), (0.75, 0.43)] {
                line((0.12, y), (0.88, y));
                painter.circle_filled(at(x, y), r.width() * 0.09, color);
            }
        }
        Icon::Down => {
            line((0.25, 0.4), (0.5, 0.65));
            line((0.5, 0.65), (0.75, 0.4));
        }
        Icon::Folder | Icon::FolderOutline | Icon::FolderAdd => {
            let points = vec![
                at(0.05, 0.25),
                at(0.4, 0.25),
                at(0.51, 0.38),
                at(0.95, 0.38),
                at(0.95, 0.9),
                at(0.05, 0.9),
            ];
            painter.add(egui::Shape::convex_polygon(
                points,
                if matches!(kind, Icon::Folder) {
                    color.gamma_multiply(0.85)
                } else {
                    Color32::TRANSPARENT
                },
                stroke,
            ));
            if matches!(kind, Icon::FolderAdd) {
                line((0.7, 0.58), (0.7, 1.0));
                line((0.5, 0.79), (0.93, 0.79));
            }
        }
        Icon::File => {
            let points = vec![
                at(0.2, 0.05),
                at(0.65, 0.05),
                at(0.88, 0.3),
                at(0.88, 0.95),
                at(0.2, 0.95),
            ];
            painter.add(egui::Shape::convex_polygon(
                points,
                color.gamma_multiply(0.8),
                stroke,
            ));
            line((0.65, 0.06), (0.65, 0.31));
            line((0.65, 0.31), (0.86, 0.31));
        }
        Icon::Copy => {
            box_at((0.1, 0.28), (0.68, 0.94), Color32::TRANSPARENT);
            box_at((0.35, 0.05), (0.9, 0.7), Color32::TRANSPARENT);
        }
        Icon::Left | Icon::Right | Icon::Move => {
            let right = !matches!(kind, Icon::Left);
            let (a, b) = if right { (0.1, 0.9) } else { (0.9, 0.1) };
            line((a, 0.5), (b, 0.5));
            let sign = if right { -1.0 } else { 1.0 };
            line((b, 0.5), (b + sign * 0.3, 0.2));
            line((b, 0.5), (b + sign * 0.3, 0.8));
        }
        Icon::Up => {
            line((0.5, 0.9), (0.5, 0.1));
            line((0.5, 0.1), (0.18, 0.45));
            line((0.5, 0.1), (0.82, 0.45));
        }
        Icon::Delete => {
            line((0.15, 0.25), (0.85, 0.25));
            line((0.35, 0.1), (0.65, 0.1));
            box_at((0.25, 0.3), (0.75, 0.95), Color32::TRANSPARENT);
            line((0.43, 0.4), (0.43, 0.83));
            line((0.59, 0.4), (0.59, 0.83));
        }
        Icon::Search => {
            painter.circle_stroke(at(0.42, 0.4), r.width() * 0.32, stroke);
            line((0.66, 0.65), (0.95, 0.95));
        }
        Icon::Refresh => {
            let points: Vec<Pos2> = (0..24)
                .map(|i| {
                    let angle = 0.5 + i as f32 / 23.0 * 5.2;
                    at(0.5 + 0.39 * angle.cos(), 0.5 + 0.39 * angle.sin())
                })
                .collect();
            painter.add(egui::Shape::line(points, stroke));
            line((0.82, 0.05), (0.82, 0.4));
            line((0.82, 0.4), (0.5, 0.35));
        }
        Icon::Terminal => {
            box_at((0.04, 0.12), (0.96, 0.88), Color32::TRANSPARENT);
            line((0.2, 0.32), (0.4, 0.5));
            line((0.4, 0.5), (0.2, 0.68));
            line((0.52, 0.68), (0.78, 0.68));
        }
        Icon::Swap => {
            line((0.1, 0.3), (0.9, 0.3));
            line((0.65, 0.05), (0.9, 0.3));
            line((0.9, 0.3), (0.65, 0.5));
            line((0.9, 0.72), (0.1, 0.72));
            line((0.35, 0.5), (0.1, 0.72));
            line((0.1, 0.72), (0.35, 0.95));
        }
        Icon::Drive => {
            box_at((0.08, 0.35), (0.92, 0.85), Color32::TRANSPARENT);
            line((0.08, 0.35), (0.25, 0.08));
            line((0.25, 0.08), (0.75, 0.08));
            line((0.75, 0.08), (0.92, 0.35));
            painter.circle_filled(at(0.77, 0.62), 1.0, color);
        }
        Icon::Connect => {
            line((0.30, 0.30), (0.70, 0.70));
            painter.circle_stroke(at(0.28, 0.28), 2.4, stroke);
            painter.circle_stroke(at(0.72, 0.72), 2.4, stroke);
        }
        Icon::Minimize => line((0.25, 0.65), (0.75, 0.65)),
        Icon::Maximize => box_at((0.25, 0.25), (0.75, 0.75), Color32::TRANSPARENT),
        Icon::Close => {
            line((0.25, 0.25), (0.75, 0.75));
            line((0.25, 0.75), (0.75, 0.25));
        }
        Icon::Brand => {
            let bronze = Color32::from_rgb(183, 125, 81);
            for i in 0..12 {
                let angle = i as f32 * std::f32::consts::TAU / 12.0;
                let d = egui::vec2(angle.cos(), angle.sin());
                painter.line_segment(
                    [
                        r.center() + d * r.width() * 0.34,
                        r.center() + d * r.width() * 0.49,
                    ],
                    Stroke::new(2.0, bronze),
                );
            }
            painter.circle_stroke(r.center(), r.width() * 0.35, Stroke::new(2.0, bronze));
            painter.text(
                r.center(),
                egui::Align2::CENTER_CENTER,
                "R",
                FontId::proportional(12.0),
                bronze,
            );
        }
    }
}

pub fn text(ui: &egui::Ui, rect: Rect, value: &str, color: Color32, size: f32, right: bool) {
    let mut job = egui::text::LayoutJob::simple_singleline(
        value.to_owned(),
        FontId::proportional(size),
        color,
    );
    job.wrap.max_width = rect.width().max(0.0);
    job.wrap.max_rows = 1;
    job.wrap.overflow_character = Some('…');
    let galley = ui.painter().layout_job(job);
    let x = if right {
        rect.right() - galley.size().x
    } else {
        rect.left()
    };
    let pos = egui::pos2(x, rect.center().y - galley.size().y / 2.0);
    ui.painter().galley(pos, galley, color);
}

pub fn tool(ui: &mut egui::Ui, kind: Icon, label: &str, enabled: bool) -> Response {
    let p = palette(ui);
    let width = if label.is_empty() {
        28.0
    } else {
        ui.painter()
            .layout_no_wrap(label.into(), FontId::proportional(14.0), p.text)
            .size()
            .x
            + 38.0
    };
    let (rect, response) = ui.allocate_exact_size(
        Vec2::new(width, ui.spacing().interact_size.y.clamp(24.0, 30.0)),
        if enabled {
            Sense::click()
        } else {
            Sense::hover()
        },
    );
    if enabled && response.hovered() {
        ui.painter().rect_filled(rect, 4.0, p.border);
    }
    let color = if enabled { p.text } else { p.disabled };
    icon(
        ui.painter(),
        Rect::from_center_size(
            egui::pos2(rect.left() + 14.0, rect.center().y),
            Vec2::splat(18.0),
        ),
        kind,
        color,
    );
    if !label.is_empty() {
        text(
            ui,
            Rect::from_min_max(egui::pos2(rect.left() + 29.0, rect.top()), rect.max),
            label,
            color,
            14.0,
            false,
        );
    }
    if enabled {
        response.on_hover_cursor(egui::CursorIcon::PointingHand)
    } else {
        response.on_hover_text("No disponible")
    }
}
