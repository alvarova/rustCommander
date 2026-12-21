//! Configuración INI, derivada de `FUN_00404030` (ancla `0x404030`).
//!
//! El original lee `FontQuality` y `FontQualityMenu` acotados a [-1, 6],
//! `DpiPerScreen` y `ForceDarkModeOptions`/`DarkMode` desde la sección
//! `[Configuration]` con `GetPrivateProfileIntA`.

use std::fs;
use std::path::Path;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Config {
    /// Calidad de fuente: -1 (por defecto) .. 6, como en el original.
    pub font_quality: i32,
    /// Calidad de fuente de menús, acotada igual.
    pub font_quality_menu: i32,
    /// `DpiPerScreen`: activa el modo por monitor.
    pub dpi_per_screen: bool,
    /// `DarkMode`: 0 = claro, 1 = oscuro, 2 = automático.
    pub dark_mode: u8,
}

impl Default for Config {
    fn default() -> Self {
        Self {
            font_quality: -1,
            font_quality_menu: -1,
            dpi_per_screen: false,
            dark_mode: 0,
        }
    }
}

/// Acota al rango observado en el pseudocódigo: [-1, 6]; -1 sigue siendo -1.
pub fn clamp_font_quality(value: i32) -> i32 {
    if value == -1 { -1 } else { value.clamp(0, 6) }
}

impl Config {
    /// Lee un INI simple; las claves ausentes conservan el valor por defecto.
    pub fn load(path: &Path) -> std::io::Result<Self> {
        let mut config = Self::default();
        let text = fs::read_to_string(path)?;
        let mut section = String::new();
        for raw in text.lines() {
            let line = raw.trim();
            if line.is_empty() || line.starts_with(';') || line.starts_with('#') {
                continue;
            }
            if line.starts_with('[') && line.ends_with(']') {
                section = line[1..line.len() - 1].trim().to_owned();
                continue;
            }
            if !section.eq_ignore_ascii_case("Configuration") {
                continue;
            }
            let Some((key, value)) = line.split_once('=') else {
                continue;
            };
            let key = key.trim();
            let value = value.trim();
            if key.eq_ignore_ascii_case("FontQuality") {
                config.font_quality = clamp_font_quality(value.parse().unwrap_or(-1));
            } else if key.eq_ignore_ascii_case("FontQualityMenu") {
                config.font_quality_menu = clamp_font_quality(value.parse().unwrap_or(-1));
            } else if key.eq_ignore_ascii_case("DpiPerScreen") {
                config.dpi_per_screen = matches!(value, "1" | "true" | "True");
            } else if key.eq_ignore_ascii_case("DarkMode") {
                config.dark_mode = value.parse().unwrap_or(0).min(2);
            }
        }
        Ok(config)
    }

    pub fn save(&self, path: &Path) -> std::io::Result<()> {
        let text = format!(
            "[Configuration]\nFontQuality={}\nFontQualityMenu={}\nDpiPerScreen={}\nDarkMode={}\n",
            self.font_quality,
            self.font_quality_menu,
            i32::from(self.dpi_per_screen),
            self.dark_mode
        );
        if let Some(parent) = path.parent() {
            fs::create_dir_all(parent)?;
        }
        fs::write(path, text)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn clamps_like_the_original() {
        assert_eq!(clamp_font_quality(-1), -1);
        assert_eq!(clamp_font_quality(99), 6);
        assert_eq!(clamp_font_quality(-3), 0);
        assert_eq!(clamp_font_quality(4), 4);
    }

    #[test]
    fn roundtrip_ini() {
        let dir = std::env::temp_dir().join("rustcommander-config-test");
        let path = dir.join("wcini.cfg");
        let config = Config {
            font_quality: 3,
            font_quality_menu: 99,
            dpi_per_screen: true,
            dark_mode: 2,
        };
        config.save(&path).unwrap();
        let loaded = Config::load(&path).unwrap();
        assert_eq!(loaded.font_quality, 3);
        assert_eq!(loaded.font_quality_menu, 6);
        assert!(loaded.dpi_per_screen);
        assert_eq!(loaded.dark_mode, 2);
        fs::remove_file(path).ok();
    }
}
