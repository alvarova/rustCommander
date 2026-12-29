//! RustCommander: rebanada vertical arranque -> ventana principal -> panel de archivos.

mod app;
mod connect;
#[cfg(target_os = "linux")]
mod desktop;
mod favorites;
mod panel;
mod terminal;
mod theme;

use app::CommanderApp;
use rc_core::AppState;
use std::path::PathBuf;

fn main() -> eframe::Result<()> {
    // Modo headless: permite a rust-anything verificar comportamiento observable.
    let args: Vec<String> = std::env::args().skip(1).collect();
    match args.first().map(String::as_str) {
        Some("--version") => {
            println!(
                "RustCommander {} (reference Total Commander {})",
                env!("CARGO_PKG_VERSION"),
                rc_core::REFERENCE_VERSION
            );
            return Ok(());
        }
        Some("--rt-string") => {
            let id: u16 = args
                .get(1)
                .and_then(|s| s.parse().ok())
                .expect("se espera un ID numérico de RT_STRING");
            println!("{}", rc_core::rt_strings::text(id).unwrap_or("<sin texto>"));
            return Ok(());
        }
        Some("--list") => {
            let path = PathBuf::from(args.get(1).map(String::as_str).unwrap_or("."));
            let entries = rc_core::fs::read_directory(&path, rc_core::SortMode::Name)
                .expect("no se pudo leer el directorio");
            for entry in entries {
                println!("{}\t{}", entry.name, entry.display_size());
            }
            return Ok(());
        }
        Some("--config") => {
            let path = PathBuf::from(args.get(1).expect("se espera una ruta de INI"));
            let config = rc_core::Config::load(&path).expect("no se pudo leer el INI");
            println!(
                "FontQuality={} FontQualityMenu={} DpiPerScreen={} DarkMode={}",
                config.font_quality,
                config.font_quality_menu,
                i32::from(config.dpi_per_screen),
                config.dark_mode
            );
            return Ok(());
        }
        _ => {}
    }

    let left = args
        .first()
        .map(PathBuf::from)
        .unwrap_or_else(|| std::env::current_dir().unwrap_or_else(|_| PathBuf::from(".")));
    let right = args
        .get(1)
        .map(PathBuf::from)
        .unwrap_or_else(std::env::temp_dir);

    let config = std::env::var_os("RUSTCOMMANDER_CONFIG")
        .map(PathBuf::from)
        .and_then(|path| rc_core::Config::load(&path).ok())
        .unwrap_or_else(|| rc_core::Config {
            dark_mode: 1,
            ..Default::default()
        });
    let dark_mode = config.dark_mode;

    let runtime = std::env::var_os("XDG_RUNTIME_DIR")
        .map(PathBuf::from)
        .unwrap_or_else(std::env::temp_dir);
    let lock = rc_core::InstanceLock::new(runtime);
    match lock.try_acquire() {
        Ok(true) => {}
        Ok(false) => {
            eprintln!(
                "Ya hay otra instancia de RustCommander (bloqueo: {})",
                lock.path().display()
            );
            return Ok(());
        }
        Err(e) => {
            eprintln!("No se pudo crear el bloqueo de instancia: {e}");
        }
    }

    let options = eframe::NativeOptions {
        renderer: eframe::Renderer::Glow,
        clipboard_shortcuts: !cfg!(target_os = "linux"),
        viewport: eframe::egui::ViewportBuilder::default()
            .with_inner_size([1240.0, 830.0])
            .with_min_inner_size([960.0, 600.0])
            .with_decorations(false)
            .with_title("RustCommander 0.1"),
        ..Default::default()
    };

    eframe::run_native(
        "RustCommander",
        options,
        Box::new(move |cc| {
            use eframe::egui::{Theme, ThemePreference};
            match dark_mode {
                1 => cc.egui_ctx.set_theme(Theme::Dark),
                2 => cc.egui_ctx.set_theme(ThemePreference::System),
                _ => cc.egui_ctx.set_theme(Theme::Light),
            }
            Ok(Box::new(CommanderApp::new(AppState::new_with_config(
                left, right, config,
            ))))
        }),
    )
}
