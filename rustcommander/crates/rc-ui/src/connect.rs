//! Asistente de conexión SSH/SFTP (RC-025, ADR-0008): pide usuario,
//! dirección, puerto, contraseña y ruta remota, monta el recurso con
//! herramientas del sistema y abre el directorio en el panel solicitante.
//! La contraseña vive solo en memoria: nunca va en argumentos, URI,
//! logs ni disco.
use eframe::egui::{self, Key};
use rc_core::PanelSide;
use std::io::Write;
use std::path::PathBuf;
use std::process::{Command, Stdio};
use std::sync::mpsc::{Receiver, TryRecvError};
use std::time::Duration;

#[derive(Clone)]
pub struct ConnectParams {
    // La contraseña nunca se muestra: `Debug` la redacta siempre.
    pub user: String,
    pub host: String,
    pub port: u16,
    pub password: String,
    pub remote_path: String,
}

impl std::fmt::Debug for ConnectParams {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.debug_struct("ConnectParams")
            .field("user", &self.user)
            .field("host", &self.host)
            .field("port", &self.port)
            .field(
                "password",
                &if self.password.is_empty() { "" } else { "***" },
            )
            .field("remote_path", &self.remote_path)
            .finish()
    }
}

pub struct Connected {
    pub path: PathBuf,
    /// Montaje sshfs propio (a desmontar al salir); `None` si es GVFS.
    pub sshfs_mount: Option<PathBuf>,
}

pub struct ConnectUi {
    open: bool,
    side: PanelSide,
    user: String,
    host: String,
    port: String,
    password: String,
    remote_path: String,
    error: Option<String>,
    notice: Option<String>,
    receiver: Option<Receiver<Result<Connected, String>>>,
    focus_user_once: bool,
}

fn user_id() -> egui::Id {
    egui::Id::NULL.with("connect-user")
}

impl ConnectUi {
    pub fn new() -> Self {
        Self {
            open: false,
            side: PanelSide::Right,
            user: String::new(),
            host: String::new(),
            port: "22".to_owned(),
            password: String::new(),
            remote_path: String::new(),
            error: None,
            notice: None,
            receiver: None,
            focus_user_once: false,
        }
    }

    pub fn is_open(&self) -> bool {
        self.open || self.receiver.is_some()
    }

    pub fn open(&mut self, side: PanelSide) {
        self.open = true;
        self.side = side;
        self.receiver = None;
        self.error = None;
        self.notice = None;
        self.password.clear();
        self.focus_user_once = true;
    }

    fn start(&mut self) {
        if self.receiver.is_some() {
            return;
        }
        let port: u16 = match self.port.trim().parse() {
            Ok(port) if port > 0 => port,
            _ => {
                self.error = Some("Puerto no válido (1-65535)".to_owned());
                return;
            }
        };
        let candidate = ConnectParams {
            user: self.user.clone(),
            host: self.host.clone(),
            port,
            password: self.password.clone(),
            remote_path: self.remote_path.clone(),
        };
        let params = match validate_params(&candidate) {
            Ok(params) => params,
            Err(error) => {
                self.error = Some(error);
                return;
            }
        };
        self.password.clear();
        self.error = None;
        self.notice = None;
        let (tx, rx) = std::sync::mpsc::channel();
        std::thread::spawn(move || {
            let _ = tx.send(connect(&params));
        });
        self.receiver = Some(rx);
    }

    /// Dibuja el asistente; al conectar devuelve el panel y la ruta a abrir.
    pub fn show(&mut self, ui: &mut egui::Ui) -> Option<(PanelSide, Connected)> {
        if let Some(receiver) = &self.receiver {
            match receiver.try_recv() {
                Ok(Ok(connected)) => {
                    self.receiver = None;
                    self.open = false;
                    return Some((self.side, connected));
                }
                Ok(Err(error)) => {
                    self.receiver = None;
                    self.error = Some(error);
                }
                Err(TryRecvError::Disconnected) => {
                    self.receiver = None;
                    self.error = Some("La conexión terminó sin resultado".to_owned());
                }
                Err(TryRecvError::Empty) => {
                    ui.ctx().request_repaint_after(Duration::from_millis(100));
                }
            }
        }
        if !self.open {
            return None;
        }
        let connecting = self.receiver.is_some();
        let side_label = match self.side {
            PanelSide::Left => "izquierdo",
            PanelSide::Right => "derecho",
        };
        let mut start = false;
        let mut cancel = false;
        egui::Window::new("Conectar por SSH")
            .collapsible(false)
            .resizable(false)
            .show(ui.ctx(), |ui| {
                ui.label(format!("El directorio se abrirá en el panel {side_label}."));
                ui.add_space(4.0);
                if self.focus_user_once {
                    self.focus_user_once = false;
                    ui.memory_mut(|m| m.request_focus(user_id()));
                }
                let field = |ui: &mut egui::Ui, label: &str, edit: egui::TextEdit<'_>| {
                    ui.horizontal(|ui| {
                        ui.label(label);
                        ui.add_sized([220.0, 20.0], edit);
                    })
                };
                field(
                    ui,
                    "Usuario:",
                    egui::TextEdit::singleline(&mut self.user)
                        .hint_text("usuario")
                        .id(user_id()),
                );
                field(
                    ui,
                    "Dirección:",
                    egui::TextEdit::singleline(&mut self.host).hint_text("servidor o IP"),
                );
                field(
                    ui,
                    "Puerto:",
                    egui::TextEdit::singleline(&mut self.port).hint_text("22"),
                );
                ui.horizontal(|ui| {
                    ui.label("Contraseña:");
                    let response = ui.add_sized(
                        [220.0, 20.0],
                        egui::TextEdit::singleline(&mut self.password)
                            .password(true)
                            .hint_text("vacía = clave/agente"),
                    );
                    start |= response.lost_focus()
                        && ui.input(|i| i.key_pressed(Key::Enter))
                        && !connecting;
                });
                field(
                    ui,
                    "Ruta remota:",
                    egui::TextEdit::singleline(&mut self.remote_path)
                        .hint_text("vacía = directorio home"),
                );
                if let Some(error) = &self.error {
                    ui.colored_label(egui::Color32::RED, error);
                }
                if let Some(notice) = &self.notice {
                    ui.label(notice);
                }
                if connecting {
                    ui.horizontal(|ui| {
                        ui.spinner();
                        ui.label("Conectando con el servidor…");
                    });
                }
                ui.add_space(4.0);
                ui.horizontal(|ui| {
                    if ui
                        .add_enabled(!connecting, egui::Button::new("Conectar"))
                        .clicked()
                    {
                        start = true;
                    }
                    if ui
                        .button(if connecting {
                            "Cancelar conexión"
                        } else {
                            "Cancelar"
                        })
                        .clicked()
                    {
                        cancel = true;
                    }
                });
            });
        if cancel {
            if self.receiver.take().is_some() {
                self.notice = Some("Conexión cancelada".to_owned());
            } else {
                self.open = false;
                self.password.clear();
            }
        } else if start {
            self.start();
        }
        None
    }
}

impl Default for ConnectUi {
    fn default() -> Self {
        Self::new()
    }
}

/// Valida y normaliza los parámetros; la contraseña pasa intacta.
pub fn validate_params(params: &ConnectParams) -> Result<ConnectParams, String> {
    let user = params.user.trim();
    let host = params.host.trim();
    let remote = params.remote_path.trim();
    let bad = |c: char| c.is_control() || matches!(c, ' ' | '@' | ':' | '/' | '\\');
    if user.is_empty() || user.chars().any(bad) {
        return Err("Usuario no válido".to_owned());
    }
    if host.is_empty() || host.chars().any(bad) {
        return Err("Dirección no válida".to_owned());
    }
    if params.port == 0 {
        return Err("Puerto no válido (1-65535)".to_owned());
    }
    if remote.chars().any(char::is_control) {
        return Err("Ruta remota no válida".to_owned());
    }
    let remote_path = if remote.is_empty() || remote.starts_with('/') {
        remote.to_owned()
    } else {
        format!("/{remote}")
    };
    Ok(ConnectParams {
        user: user.to_owned(),
        host: host.to_owned(),
        port: params.port,
        password: params.password.clone(),
        remote_path,
    })
}

fn percent_encode_path(path: &str) -> String {
    let mut encoded = String::new();
    for byte in path.bytes() {
        match byte {
            b'A'..=b'Z' | b'a'..=b'z' | b'0'..=b'9' | b'-' | b'.' | b'_' | b'~' | b'/' => {
                encoded.push(byte as char)
            }
            _ => encoded.push_str(&format!("%{byte:02X}")),
        }
    }
    encoded
}

/// URI `sftp://` sin contraseña, para GVFS y para la barra de ruta (RC-022).
pub fn sftp_uri(params: &ConnectParams) -> String {
    if params.remote_path.is_empty() {
        format!("sftp://{}@{}:{}", params.user, params.host, params.port)
    } else {
        format!(
            "sftp://{}@{}:{}{}",
            params.user,
            params.host,
            params.port,
            percent_encode_path(&params.remote_path)
        )
    }
}

/// Destino sshfs `usuario@servidor:ruta` (sin contraseña).
pub fn sshfs_target(params: &ConnectParams) -> String {
    format!("{}@{}:{}", params.user, params.host, params.remote_path)
}

pub fn sshfs_args(params: &ConnectParams, mountpoint: &std::path::Path) -> Vec<String> {
    vec![
        "-p".to_owned(),
        params.port.to_string(),
        "-o".to_owned(),
        "StrictHostKeyChecking=accept-new".to_owned(),
        "-o".to_owned(),
        "ConnectTimeout=15".to_owned(),
        sshfs_target(params),
        mountpoint.display().to_string(),
    ]
}

pub fn mount_slug(params: &ConnectParams) -> String {
    format!("{}@{}-{}", params.user, params.host, params.port)
        .chars()
        .map(|c| {
            if c.is_ascii_alphanumeric() || matches!(c, '@' | '.' | '-') {
                c
            } else {
                '-'
            }
        })
        .collect()
}

fn mountpoint_root() -> PathBuf {
    #[cfg(target_os = "linux")]
    if let Some(runtime) = std::env::var_os("XDG_RUNTIME_DIR").filter(|v| !v.is_empty()) {
        return PathBuf::from(runtime).join("rustcommander-ssh");
    }
    std::env::temp_dir().join("rustcommander-ssh")
}

fn tool_in_dir_path(name: &str, path: &std::ffi::OsStr) -> bool {
    let mut candidates = vec![name.to_owned()];
    if cfg!(windows) {
        candidates.push(format!("{name}.exe"));
    }
    std::env::split_paths(path).any(|dir| {
        candidates
            .iter()
            .any(|candidate| is_executable(&dir.join(candidate)))
    })
}

fn tool_present(name: &str) -> bool {
    tool_in_dir_path(name, &std::env::var_os("PATH").unwrap_or_default())
}

#[cfg(unix)]
fn is_executable(path: &std::path::Path) -> bool {
    use std::os::unix::fs::PermissionsExt;
    std::fs::metadata(path)
        .map(|m| m.is_file() && m.permissions().mode() & 0o111 != 0)
        .unwrap_or(false)
}

#[cfg(not(unix))]
fn is_executable(path: &std::path::Path) -> bool {
    path.is_file()
}

fn is_mounted(mountpoint: &std::path::Path) -> bool {
    #[cfg(target_os = "linux")]
    {
        if let Ok(mounts) = std::fs::read_to_string("/proc/mounts") {
            let needle = mountpoint.display().to_string();
            return mounts
                .lines()
                .any(|line| line.split_whitespace().nth(1) == Some(needle.as_str()));
        }
        false
    }
    #[cfg(not(target_os = "linux"))]
    {
        let listed = Command::new("mount").output().map(|o| {
            String::from_utf8_lossy(&o.stdout).contains(&mountpoint.display().to_string())
        });
        listed.unwrap_or(false)
    }
}

fn command_with_timeout(program: &str, args: &[String]) -> Command {
    #[cfg(target_os = "linux")]
    {
        let mut command = Command::new("timeout");
        command.args(["-k", "2s", "30s", program]);
        command.args(args);
        command
    }
    #[cfg(not(target_os = "linux"))]
    {
        let mut command = Command::new(program);
        command.args(args);
        command
    }
}

fn clean_error(text: &str, password: &str) -> String {
    let text = if password.is_empty() {
        text.to_owned()
    } else {
        text.replace(password, "***")
    };
    let flat = text.split_whitespace().collect::<Vec<_>>().join(" ");
    flat.chars().take(300).collect()
}

fn remote_target(mountpoint: &std::path::Path, remote_path: &str) -> PathBuf {
    let relative = remote_path.trim_start_matches('/');
    if relative.is_empty() {
        mountpoint.to_path_buf()
    } else {
        mountpoint.join(relative)
    }
}

fn connect_sshfs(params: &ConnectParams) -> Result<Connected, String> {
    let mountpoint = mountpoint_root().join(mount_slug(params));
    std::fs::create_dir_all(&mountpoint)
        .map_err(|_| "No se pudo crear la carpeta de montaje".to_owned())?;
    let target = remote_target(&mountpoint, &params.remote_path);
    if is_mounted(&mountpoint) {
        return if target.exists() {
            Ok(Connected {
                path: target,
                sshfs_mount: Some(mountpoint),
            })
        } else {
            Err("La ruta remota no existe en el servidor".to_owned())
        };
    }
    let args = sshfs_args(params, &mountpoint);
    let mut command = if !params.password.is_empty() && tool_present("sshpass") {
        let mut all = vec!["-e".to_owned(), "sshfs".to_owned()];
        all.extend(args);
        let mut command = command_with_timeout("sshpass", &all);
        command.env("SSHPASS", &params.password);
        command
    } else {
        command_with_timeout("sshfs", &args)
    };
    let output = command
        .stdin(Stdio::null())
        .output()
        .map_err(|_| "No se pudo ejecutar sshfs".to_owned())?;
    if !output.status.success() {
        return Err(format!(
            "sshfs no pudo montar el recurso: {}",
            clean_error(&String::from_utf8_lossy(&output.stderr), &params.password)
        ));
    }
    if !target.exists() {
        unmount_mountpoint(&mountpoint);
        return Err("La ruta remota no existe en el servidor".to_owned());
    }
    Ok(Connected {
        path: target,
        sshfs_mount: Some(mountpoint),
    })
}

#[cfg(target_os = "linux")]
fn connect_gio(params: &ConnectParams) -> Result<Connected, String> {
    let uri = sftp_uri(params);
    let mut command =
        command_with_timeout("gio", &["mount".to_owned(), "--".to_owned(), uri.clone()]);
    command
        .stdin(if params.password.is_empty() {
            Stdio::null()
        } else {
            Stdio::piped()
        })
        .stdout(Stdio::piped())
        .stderr(Stdio::piped());
    let mut child = command
        .spawn()
        .map_err(|_| "No se pudo ejecutar gio mount".to_owned())?;
    if let Some(mut stdin) = child.stdin.take() {
        let _ = writeln!(stdin, "{}", params.password);
    }
    let output = child
        .wait_with_output()
        .map_err(|_| "gio mount no terminó".to_owned())?;
    if !output.status.success() {
        return Err(format!(
            "GVFS no pudo montar el recurso: {}. Instale sshfs+sshpass, o monte \
             el servidor en el explorador y pegue su URI sftp:// en la barra de ruta.",
            clean_error(&String::from_utf8_lossy(&output.stderr), &params.password)
        ));
    }
    let path = rc_core::location::resolve(&uri)
        .map_err(|_| "El recurso se montó pero no se pudo resolver su ruta local".to_owned())?;
    Ok(Connected {
        path,
        sshfs_mount: None,
    })
}

fn connect(params: &ConnectParams) -> Result<Connected, String> {
    let params = validate_params(params)?;
    if tool_present("sshfs") {
        return connect_sshfs(&params);
    }
    #[cfg(target_os = "linux")]
    {
        if tool_present("gio") {
            return connect_gio(&params);
        }
        Err(
            "Falta sshfs/sshpass y GVFS (gio): instale sshfs y sshpass, \\
             o monte el servidor en el explorador y pegue su URI sftp:// en la barra de ruta."
                .to_owned(),
        )
    }
    #[cfg(target_os = "macos")]
    {
        Err(
            "Falta sshfs (requiere macFUSE): instálelo, o conéctese con la \\
             Terminal/Finder y pegue la ruta local en la barra de ruta."
                .to_owned(),
        )
    }
    #[cfg(not(any(target_os = "linux", target_os = "macos")))]
    {
        Err(
            "Falta sshfs para montar por SSH en este sistema: use WinSCP u \\
             otro cliente, o Monte el recurso y pegue su ruta local en la barra de ruta."
                .to_owned(),
        )
    }
}

fn unmount_mountpoint(mountpoint: &std::path::Path) {
    #[cfg(target_os = "linux")]
    let _ = Command::new("fusermount")
        .args(["-u"])
        .arg(mountpoint)
        .stdin(Stdio::null())
        .output();
    #[cfg(target_os = "macos")]
    let _ = Command::new("umount")
        .arg(mountpoint)
        .stdin(Stdio::null())
        .output();
    #[cfg(not(any(target_os = "linux", target_os = "macos")))]
    let _ = mountpoint;
}

/// Desmonta en segundo plano los sshfs propios al salir (best effort).
pub fn unmount_sshfs_mounts(mounts: Vec<PathBuf>) {
    for mountpoint in mounts {
        std::thread::spawn(move || unmount_mountpoint(&mountpoint));
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn params() -> ConnectParams {
        ConnectParams {
            user: "ana".to_owned(),
            host: "ejemplo.local".to_owned(),
            port: 2222,
            password: "secreto".to_owned(),
            remote_path: "mis docs/C:".to_owned(),
        }
    }

    #[test]
    fn builders_never_include_the_password() {
        let normalized = validate_params(&params()).unwrap();
        assert_eq!(normalized.remote_path, "/mis docs/C:");
        let uri = sftp_uri(&normalized);
        assert_eq!(uri, "sftp://ana@ejemplo.local:2222/mis%20docs/C%3A");
        assert!(!uri.contains("secreto"));
        let args = sshfs_args(&normalized, std::path::Path::new("/tmp/mnt"));
        assert!(args.iter().all(|a| !a.contains("secreto")));
        assert!(args.contains(&"2222".to_owned()));
        assert_eq!(mount_slug(&normalized), "ana@ejemplo.local-2222");
        assert_eq!(sshfs_target(&normalized), "ana@ejemplo.local:/mis docs/C:");
        let home = validate_params(&ConnectParams {
            remote_path: "  ".to_owned(),
            ..params()
        })
        .unwrap();
        assert_eq!(home.remote_path, "");
        assert_eq!(sftp_uri(&home), "sftp://ana@ejemplo.local:2222");
    }

    #[test]
    fn validation_rejects_bad_user_host_and_port_without_leaking_password() {
        for bad in [
            ConnectParams {
                user: " ".to_owned(),
                ..params()
            },
            ConnectParams {
                user: "a@b".to_owned(),
                ..params()
            },
            ConnectParams {
                host: "mi host".to_owned(),
                ..params()
            },
            ConnectParams {
                host: String::new(),
                ..params()
            },
            ConnectParams {
                port: 0,
                ..params()
            },
            ConnectParams {
                remote_path: "ruta\nmala".to_owned(),
                ..params()
            },
        ] {
            let error = validate_params(&bad).unwrap_err();
            assert!(!error.contains("secreto"), "{error}");
        }
    }

    #[test]
    fn tool_lookup_uses_path_directories() {
        let dir = std::env::temp_dir().join(format!("rc-connect-path-{}", std::process::id()));
        std::fs::create_dir_all(&dir).unwrap();
        #[cfg(unix)]
        {
            use std::os::unix::fs::PermissionsExt;
            let file = dir.join("sshfs");
            std::fs::write(&file, b"#!").unwrap();
            std::fs::set_permissions(&file, std::fs::Permissions::from_mode(0o755)).unwrap();
            assert!(tool_in_dir_path("sshfs", dir.as_os_str()));
        }
        assert!(!tool_in_dir_path("no-existe-sshfs", dir.as_os_str()));
        std::fs::remove_dir_all(dir).unwrap();
    }

    #[test]
    fn open_clears_password_and_remembers_side() {
        let mut ui = ConnectUi::new();
        ui.password = "secreto".to_owned();
        ui.open(PanelSide::Right);
        assert!(ui.is_open());
        assert_eq!(ui.side, PanelSide::Right);
        assert!(ui.password.is_empty());
    }
}
