//! Traducción de ubicaciones introducidas en la barra de ruta.
//! Linux: un recurso GVFS ya montado se convierte en su ruta FUSE local.
//! No se montan recursos ni se solicitan credenciales desde esta capa.

use std::path::PathBuf;

pub fn resolve(input: &str) -> Result<PathBuf, String> {
    resolve_with(input, mounted_path)
}

fn resolve_with(
    input: &str,
    mounted: impl FnOnce(&str) -> Result<PathBuf, String>,
) -> Result<PathBuf, String> {
    let input = input.trim();
    if input.is_empty() {
        return Err("Ruta no válida: vacía".into());
    }
    let Some((scheme, rest)) = input.split_once("://").filter(|(scheme, _)| {
        scheme.starts_with(|c: char| c.is_ascii_alphabetic())
            && scheme
                .chars()
                .all(|c| c.is_ascii_alphanumeric() || matches!(c, '+' | '-' | '.'))
    }) else {
        return Ok(PathBuf::from(input));
    };
    let scheme = scheme.to_ascii_lowercase();
    if !matches!(scheme.as_str(), "sftp" | "smb") {
        return Err("Protocolo no soportado; introduzca una ruta del sistema de archivos".into());
    }
    let authority = rest.split('/').next().unwrap_or_default();
    if authority.is_empty()
        || authority.rsplit_once('@').is_some_and(|(user, host)| {
            user.is_empty()
                || host.is_empty()
                || user.contains(':')
                || user.contains('@')
                || user.to_ascii_lowercase().contains("%3a")
        })
        || rest.contains(['?', '#'])
        || rest.chars().any(char::is_control)
        || ["%00", "%0a", "%0d"]
            .iter()
            .any(|part| rest.to_ascii_lowercase().contains(part))
    {
        // Nunca devolver ni registrar la URI introducida: podría contener una contraseña.
        return Err("Dirección de red no válida; use sftp://usuario@servidor/ruta o smb://servidor/recurso, sin contraseña".into());
    }
    mounted(&format!("{scheme}://{rest}"))
}

#[cfg(target_os = "linux")]
fn mounted_path(uri: &str) -> Result<PathBuf, String> {
    // LC_ALL=C estabiliza la etiqueta «local path:». El comando no lee stdin,
    // no pasa por shell y se acota con timeout (coreutils).
    use std::process::{Command, Stdio};
    let output = Command::new("timeout")
        .args([
            "-k",
            "1s",
            "8s",
            "gio",
            "info",
            "-a",
            "standard::type",
            "--",
            uri,
        ])
        .env("LC_ALL", "C")
        .stdin(Stdio::null())
        .output()
        .map_err(|_| "No se pudo ejecutar gio/timeout; use la ruta de montaje local".to_owned())?;
    if !output.status.success() {
        return Err(match output.status.code() {
            Some(124 | 137) => "El recurso de red no respondió a tiempo".into(),
            Some(126 | 127) => "No se pudo ejecutar gio; use la ruta de montaje local".into(),
            _ => "No se pudo acceder al recurso de red; conéctelo primero en el explorador del sistema y vuelva a intentarlo".into(),
        });
    }
    let info = std::str::from_utf8(&output.stdout)
        .map_err(|_| "La ruta local del recurso no es Unicode".to_owned())?;
    local_path_from_info(info)
}

#[cfg(any(target_os = "linux", test))]
fn local_path_from_info(info: &str) -> Result<PathBuf, String> {
    let mut paths = info
        .lines()
        .filter_map(|line| line.strip_prefix("local path: "));
    if let Some(value) = paths.next()
        && paths.next().is_none()
        && value.starts_with('/')
        && !value.chars().any(char::is_control)
    {
        return Ok(PathBuf::from(value));
    }
    Err("El recurso no tiene una ruta local GVFS/FUSE; conéctelo en el explorador y compruebe el montaje".into())
}

#[cfg(not(target_os = "linux"))]
fn mounted_path(_uri: &str) -> Result<PathBuf, String> {
    Err("Las URI de red aún no están soportadas en esta plataforma; use una ruta de red o un volumen ya montado por el sistema".into())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn local_paths_and_network_uri_dispatch_are_distinct() {
        let unexpected = |_uri: &str| panic!("No se debe consultar la red");
        assert_eq!(
            resolve_with("/tmp/a con espacios", unexpected).unwrap(),
            PathBuf::from("/tmp/a con espacios")
        );
        assert_eq!(
            resolve_with("Z:\\Documentos", unexpected).unwrap(),
            PathBuf::from("Z:\\Documentos")
        );
        assert_eq!(
            resolve_with("/tmp/foo://bar", unexpected).unwrap(),
            PathBuf::from("/tmp/foo://bar")
        );
        let expected = PathBuf::from("/run/user/1000/gvfs/sftp:host=server,user=user/C:/My Files");
        let result = resolve_with("SFTP://user@server/C%3A/My%20Files", |uri| {
            assert_eq!(uri, "sftp://user@server/C%3A/My%20Files");
            Ok(expected.clone())
        })
        .unwrap();
        assert_eq!(result, expected);
        assert!(
            resolve_with("smb://server/share", |_| Ok(PathBuf::from(
                "/mounted/share"
            )))
            .is_ok()
        );
    }

    #[test]
    fn rejects_credentials_and_unsupported_or_ambiguous_uris_without_dispatch() {
        for input in [
            "sftp://user:secret@server/",
            "sftp://user%3Asecret@server/",
            "sftp://user@server/?password=secret",
            "sftp://user@server/path%0a",
            "sftp:///",
            "ftp://server/",
        ] {
            let error = resolve_with(input, |_| panic!("No se debe consultar la red")).unwrap_err();
            assert!(!error.contains("secret"));
        }
    }

    #[test]
    fn gio_output_requires_unique_absolute_local_path() {
        let info = "type: directory\nuri: sftp://user@server/C%3A/My%20Files\nlocal path: /run/user/1000/gvfs/sftp:host=server,user=user/C:/My Files\nattributes:\n  standard::type: 2\n";
        assert_eq!(
            local_path_from_info(info).unwrap(),
            PathBuf::from("/run/user/1000/gvfs/sftp:host=server,user=user/C:/My Files")
        );
        assert!(local_path_from_info("type: directory\n").is_err());
        assert!(local_path_from_info("local path: relative/path\n").is_err());
        assert!(local_path_from_info("local path: /tmp/a\nlocal path: /tmp/b\n").is_err());
    }
}
