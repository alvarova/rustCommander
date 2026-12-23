use rc_core::OperationKind;
use std::{
    io::{BufRead, BufReader, Write},
    os::unix::ffi::{OsStrExt, OsStringExt},
    path::PathBuf,
    process::{Child, Command, Stdio},
    sync::mpsc,
};

const FILES: &str = "x-special/gnome-copied-files";

fn uri(path: &std::path::Path) -> Result<String, String> {
    let path = std::path::absolute(path).map_err(|e| e.to_string())?;
    let mut uri = String::from("file://");
    for &b in path.as_os_str().as_bytes() {
        if b.is_ascii_alphanumeric() || b"/-._~".contains(&b) {
            uri.push(char::from(b));
        } else {
            use std::fmt::Write;
            write!(uri, "%{b:02X}").unwrap();
        }
    }
    Ok(uri)
}

fn parse(data: &[u8], with_action: bool) -> Result<(OperationKind, Vec<PathBuf>), String> {
    let text = std::str::from_utf8(data).map_err(|e| e.to_string())?;
    let mut lines = text.lines();
    let kind = if with_action {
        match lines.next() {
            Some("copy") => OperationKind::Copy,
            Some("cut") => OperationKind::Move,
            _ => return Err("Acción de portapapeles inválida".into()),
        }
    } else {
        OperationKind::Copy
    };
    let mut sources = Vec::new();
    for line in lines.filter(|line| !line.is_empty() && !line.starts_with('#')) {
        let path = line
            .strip_prefix("file://")
            .and_then(|p| {
                if p.starts_with('/') {
                    Some(p)
                } else {
                    p.strip_prefix("localhost").filter(|p| p.starts_with('/'))
                }
            })
            .ok_or("Solo se admiten rutas locales file://")?;
        let mut chars = path.as_bytes().iter().copied();
        let mut bytes = Vec::new();
        while let Some(b) = chars.next() {
            if b == b'%' {
                let digit = |b: Option<u8>| {
                    b.and_then(|b| char::from(b).to_digit(16))
                        .ok_or("URI inválida")
                };
                bytes.push((digit(chars.next())? * 16 + digit(chars.next())?) as u8);
            } else {
                bytes.push(b);
            }
        }
        if bytes.contains(&0) {
            return Err("Ruta inválida".into());
        }
        let path = PathBuf::from(std::ffi::OsString::from_vec(bytes));
        if !sources.contains(&path) {
            sources.push(path);
        }
    }
    if sources.is_empty() {
        return Err("El portapapeles no contiene archivos".into());
    }
    Ok((kind, sources))
}

pub fn publish(kind: OperationKind, sources: &[PathBuf]) -> Result<(), String> {
    let mut payload = if kind == OperationKind::Move {
        "cut\n".to_owned()
    } else {
        "copy\n".to_owned()
    };
    for path in sources {
        payload.push_str(&uri(path)?);
        payload.push('\n');
    }
    let mut command = if std::env::var_os("WAYLAND_DISPLAY").is_some() {
        let mut cmd = Command::new("wl-copy");
        cmd.args(["--type", FILES]);
        cmd
    } else {
        let mut cmd = Command::new("xclip");
        cmd.args(["-selection", "clipboard", "-in", "-target", FILES]);
        cmd
    };
    let mut child = command
        .stdin(Stdio::piped())
        .stdout(Stdio::null())
        .stderr(Stdio::null())
        .spawn()
        .map_err(|e| format!("Portapapeles: {e}"))?;
    let written = child.stdin.take().unwrap().write_all(payload.as_bytes());
    let status = child.wait().map_err(|e| e.to_string())?;
    written.map_err(|e| e.to_string())?;
    if status.success() {
        Ok(())
    } else {
        Err("No se pudo publicar el portapapeles".into())
    }
}

pub fn paste_text() -> Option<String> {
    let mut command = Command::new("timeout");
    command.arg("2s");
    if std::env::var_os("WAYLAND_DISPLAY").is_some() {
        command.args(["wl-paste", "--no-newline", "--type", "text"]);
    } else {
        command.args([
            "xclip",
            "-selection",
            "clipboard",
            "-out",
            "-target",
            "UTF8_STRING",
        ]);
    }
    let result = command.output().ok()?;
    result
        .status
        .success()
        .then(|| String::from_utf8_lossy(&result.stdout).replace("\r\n", "\n"))
}

pub fn read() -> Result<(OperationKind, Vec<PathBuf>), String> {
    for (mime, with_action) in [(FILES, true), ("text/uri-list", false)] {
        let mut cmd = Command::new("timeout");
        cmd.arg("2s");
        if std::env::var_os("WAYLAND_DISPLAY").is_some() {
            cmd.args(["wl-paste", "--type", mime]);
        } else {
            cmd.args(["xclip", "-selection", "clipboard", "-out", "-target", mime]);
        }
        if let Ok(output) = cmd.output()
            && output.status.success()
        {
            return parse(&output.stdout, with_action);
        }
    }
    Err("El portapapeles del sistema no ofrece una lista de archivos".into())
}

pub struct Tray {
    child: Child,
    pub events: mpsc::Receiver<String>,
    pub hidden: bool,
}

impl Tray {
    pub fn start(ctx: eframe::egui::Context) -> Result<Self, String> {
        let mut child = Command::new("/usr/bin/python3")
            .args(["-c", include_str!("tray.py")])
            .stdout(Stdio::piped())
            .spawn()
            .map_err(|e| format!("Bandeja: {e}"))?;
        let stdout = child.stdout.take().unwrap();
        let (tx, events) = mpsc::channel();
        std::thread::spawn(move || {
            for line in BufReader::new(stdout).lines().map_while(Result::ok) {
                if tx.send(line).is_err() {
                    break;
                }
                ctx.request_repaint();
            }
            drop(tx);
            ctx.request_repaint();
        });
        Ok(Self {
            child,
            events,
            hidden: false,
        })
    }
}

impl Drop for Tray {
    fn drop(&mut self) {
        let _ = self.child.kill();
        let _ = self.child.wait();
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn clipboard_roundtrip_and_copy_only_uri_list() {
        let path = PathBuf::from("/tmp/ñ #%.txt");
        let encoded = uri(&path).unwrap();
        assert_eq!(
            parse(format!("cut\n{encoded}\n").as_bytes(), true).unwrap(),
            (OperationKind::Move, vec![path.clone()])
        );
        assert_eq!(
            parse(encoded.as_bytes(), false).unwrap(),
            (OperationKind::Copy, vec![path])
        );
        for invalid in [
            "file://server/tmp/a",
            "file:///bad%0",
            "file:///bad%00",
            "https://localhost/a",
        ] {
            assert!(parse(invalid.as_bytes(), false).is_err());
        }
    }
}
